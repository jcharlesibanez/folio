// A bound book in cross-section: spine, two boards, a stack of leaves on each side and the leaves in the air.
// Everything is worked out in the x/y plane (x across the spine, y up) and then drawn along z.
//
// Leaves are glued along the spine, which leans over as you read. Each resting leaf leaves the spine at a right
// angle and bends round the nearer hinge until it lies along its board, so the stacks nest like the real thing.
// A turning leaf blends between its two resting shapes, outer edge first, and never changes length.
#pragma once
#include "shapes.h"
#include <QPointF>
#include <QVariantList>
#include <vector>

class BookModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(double width MEMBER m_w WRITE setWidth NOTIFY sizeChanged)      // page, cm
    Q_PROPERTY(double height MEMBER m_h WRITE setHeight NOTIFY sizeChanged)
    Q_PROPERTY(double block MEMBER m_t WRITE setBlock NOTIFY sizeChanged)      // thickness of all the pages together
    Q_PROPERTY(int pages MEMBER m_pages WRITE setPages NOTIFY sizeChanged)
    Q_PROPERTY(int sheets READ sheets NOTIFY sizeChanged)
    Q_PROPERTY(double open MEMBER m_open WRITE setOpen NOTIFY poseChanged)     // 0 closed, 1 open
    Q_PROPERTY(double foreground READ topHeight NOTIFY poseChanged)            // height of the page surface
    // whole sheets
    Q_PROPERTY(int landed READ landed NOTIFY sheetsChanged)                    // lying on the left
    Q_PROPERTY(int resting READ resting NOTIFY sheetsChanged)                  // first one still lying on the right
    Q_PROPERTY(int goal READ goal WRITE setGoal NOTIFY goalChanged)            // sheets that will be on the left
    Q_PROPERTY(bool moving READ moving NOTIFY sheetsChanged)
    // where the rigid parts are; angles in degrees about z
    Q_PROPERTY(QVector3D frontPos READ frontPos NOTIFY poseChanged)
    Q_PROPERTY(QVector3D backPos READ backPos NOTIFY poseChanged)
    Q_PROPERTY(double frontAngle READ frontAngle NOTIFY poseChanged)
    Q_PROPERTY(double backAngle READ backAngle NOTIFY poseChanged)
    Q_PROPERTY(double spineAngle READ spineAngle NOTIFY poseChanged)
    Q_PROPERTY(double spineRound READ spineRound NOTIFY poseChanged)           // 1 = as round as when closed
public:
    static constexpr double Board = 0.30, Over = 0.32;
    static constexpr int MaxAir = 7;
        // One leaf, or a clump of `count` leaves going over together when there is a long way to go
    struct Flight { int sheet; double t = 0, v = 0; bool forward = true; int count = 1; int slot = 0; int end() const { return sheet + count; } };

    BookModel() { pose(); }
    void setWidth(double v) { if (v != m_w) { m_w = v; resized(); } }
    void setHeight(double v) { if (v != m_h) { m_h = v; resized(); } }
    void setBlock(double v) { if (v != m_t) { m_t = v; resized(); } }
    void setPages(int v);
    void setOpen(double v) { if (v != m_open) { m_open = v; pose(); } }
    int sheets() const { return (m_pages + 1) / 2; }
    int landed() const { return m_landed; }
    int resting() const { return m_air.empty() ? m_landed : m_air.back().end(); }
    int goal() const { return m_goal; }
    void setGoal(int g);
    bool moving() const { return !m_frozen && ((!m_air.empty() && !(m_air.size() == 1 && m_held >= 0 && m_still)) || m_goal != m_turned); }
    QVector3D frontPos() const { return { float(L.x()), float(L.y()), 0 }; }
    QVector3D backPos() const { return { float(R.x()), float(R.y()), 0 }; }
    double frontAngle() const { return qRadiansToDegrees(B); }
    double backAngle() const { return qRadiansToDegrees(K); }
    double spineAngle() const { return qRadiansToDegrees(S); }
    double spineRound() const { return m_round; }
    double topHeight() const { return Board + (m_open < 0.5 ? m_t : qMax(tL, tR)); }

    // Move the leaves in the air on by dt seconds
    Q_INVOKABLE void advance(double dt);
    // Put the book at a sheet without any animation
    Q_INVOKABLE void jump(int sheet);
    // Put one leaf partway, 0..1; it stays there while frozen
    Q_INVOKABLE void hold(int sheet, double t);
    Q_PROPERTY(bool frozen MEMBER m_frozen NOTIFY sheetsChanged)
    // Take hold of the next leaf (1) or the last one turned (-1) with the mouse, move its near corner to x, let go
    Q_INVOKABLE bool grab(int dir);
    Q_INVOKABLE void drag(double x);
    Q_INVOKABLE void pull(double t) { m_pull = t; m_still = false; emit sheetsChanged(); }   // or straight to a stage of the turn
    Q_INVOKABLE QPointF corner(double t) const;                  // where its near corner would be at stage t
    Q_INVOKABLE void letGo(double speed);                        // cm a second, to the right
    Q_PROPERTY(bool grabbed READ grabbed NOTIFY sheetsChanged)
    bool grabbed() const { return m_held >= 0; }
    // Pages that will be on show between here and the goal, soonest first
    Q_INVOKABLE QVariantList pagesAhead() const;
    // Start the next leaf only once the last one has got clear
    Q_INVOKABLE bool ready() const { return m_goal == m_turned && canLaunch(m_goal > m_landed); }

    // --- shapes, used by BookMesh ---
    using Curve = std::vector<QPointF>;
    static const std::vector<double> &samples();                 // positions along a leaf, 0..1, dense at the spine
    Curve resting(bool right, double p, double length) const;    // p = height above that side's board
    Curve lining(bool right) const;                              // endpaper on a board
    Curve flying(const Flight &f, double z01) const;             // z01: 0 far edge, 1 near edge
    const Flight *flight(int sheet) const;
    const Flight *inSlot(int slot) const;                        // a leaf keeps its slot all the way over
    double width() const { return m_w; }
    double height() const { return m_h; }
    double leftDepth() const { return tL; }
    double rightDepth() const { return tR; }
    QList<QVector3D> clothOutline() const;
    double bulge() const { return qMin(0.75, 0.25 + m_t * 0.16); }
signals:
    void sizeChanged();
    void poseChanged();
    void sheetsChanged();
    void goalChanged();
private:
    struct Rest { double lead, phi, reach, base, sign, bump; };
    Rest rest(bool right, double p, double depth) const;
    double angle(const Rest &r, double s) const;
    Curve trace(QPointF from, const std::function<double(double)> &angleAt, double length) const;
    QPointF root(double fromBack) const;                         // where a leaf at this depth is glued
    double spineLead(double fromBack) const;
    double sheetDepth() const { return m_t / qMax(1, sheets()); }
    bool canLaunch(bool forward) const;
    int clump(int from) const;                                   // how many leaves to send at once
    int freeSlot() const;
    void resized();
    void pose();

    double m_w = 21, m_h = 28, m_t = 1, m_open = 0;
    bool m_frozen = false, m_still = false;
    int m_held = -1, m_clump = 1;                                // leaf in your hand
    double m_pull = 0;
    int m_pages = 0, m_landed = 0, m_goal = 0, m_turned = 0;
    std::vector<Flight> m_air;                                   // in sheet order, no gaps
    QPointF L, R;                                                // hinges: inner corners of the front and back boards
    double S = 0, B = 0, K = 0;                                  // directions of: leaves at the spine, front board, back board
    double tL = 0, tR = 1, m_round = 1;
};

// One drawable piece of the book
class BookMesh : public Shape
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(BookModel *book MEMBER m_book WRITE setBook NOTIFY changed)
    Q_PROPERTY(Part part MEMBER m_part NOTIFY changed)
    Q_PROPERTY(int slot MEMBER m_slot NOTIFY changed)            // for leaves in the air: which of them, 0..MaxAir-1
    Q_PROPERTY(int sheet MEMBER m_sheet NOTIFY sheetChanged)     // which leaf that is right now, or -1
    Q_PROPERTY(int frontPage READ frontPage NOTIFY sheetChanged)
    Q_PROPERTY(int backPage READ backPage NOTIFY sheetChanged)
public:
    enum Part { LeftPage, RightPage, LeftStack, RightStack, FrontPaper, BackPaper, AirFront, AirBack, Cloth };
    Q_ENUM(Part)
    int frontPage() const { return m_sheet < 0 ? 0 : 2 * m_sheet + 1; }
    int backPage() const { return m_sheet < 0 ? 0 : 2 * (m_sheet + m_count); }
    BookMesh() { connect(this, &BookMesh::changed, this, &Shape::rebuild); }
    void setBook(BookModel *b);
signals:
    void changed();
    void sheetChanged();
protected:
    Mesh build() const override;
private:
    void refresh();
    BookModel *m_book = nullptr;
    Part m_part = RightPage;
    int m_slot = 0, m_sheet = -1, m_count = 1;
};
