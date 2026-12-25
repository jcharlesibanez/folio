#pragma once
#include <QQuick3DTextureData>
#include <QRectF>
#include <QSizeF>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>
#include <atomic>
#include <memory>
#include <vector>

namespace Poppler { class Document; }

// Opens a PDF ready for drawing, using the password given for it earlier if there was one.
// Null if it is missing, damaged or still locked.
std::unique_ptr<Poppler::Document> openPdf(const QString &path);

struct PdfFacts { QString title, error; int pages = 0; QSizeF cm{ 21.59, 27.94 }; bool locked = false; };
PdfFacts probePdf(const QString &path);
// Remembers a password until Folio quits (never saved). False if it is wrong.
bool unlockPdf(const QString &path, const QString &password);

// Page one of a PDF as a 3D texture, drawn on a panel of the given width/height ratio.
// Rendered on a worker thread; the texture is empty until `ready`.
class CoverTexture : public QQuick3DTextureData
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString path MEMBER m_path NOTIFY changed)
    Q_PROPERTY(QString title MEMBER m_title NOTIFY changed)   // written on the cover if there is no page to show
    Q_PROPERTY(bool blank MEMBER m_blank NOTIFY changed)      // the PDF cannot be drawn (missing, damaged, locked)
    Q_PROPERTY(qreal aspect MEMBER m_aspect NOTIFY changed)
    Q_PROPERTY(int pixels MEMBER m_pixels NOTIFY changed)     // texture width
    Q_PROPERTY(bool ready MEMBER m_ready NOTIFY readyChanged)
public:
    CoverTexture();
signals:
    void changed();
    void readyChanged();
private:
    void start();
    QString m_path, m_title;
    qreal m_aspect = 0.77;
    int m_pixels = 1024;
    bool m_blank = false, m_ready = false, m_queued = false;
    int m_serial = 0;                   // drops results that a newer request has replaced
};

// One page, or part of one, as a 3D texture. Pages of another shape are centred on white paper.
// `region` is in fractions of the page; `pixels` is how wide the whole page would be at this sharpness.
class PageTexture : public QQuick3DTextureData
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString path MEMBER m_path NOTIFY changed)
    Q_PROPERTY(int page MEMBER m_page NOTIFY changed)             // from 1; 0 = nothing
    Q_PROPERTY(qreal aspect MEMBER m_aspect NOTIFY changed)       // width / height of the book's pages
    Q_PROPERTY(int pixels MEMBER m_pixels NOTIFY changed)
    Q_PROPERTY(QRectF region MEMBER m_region NOTIFY changed)
    Q_PROPERTY(QVariantList marks MEMBER m_marks NOTIFY marksChanged)  // search hits: rects in fractions of the PDF page; the current one first if markFirst
    Q_PROPERTY(bool markFirst MEMBER m_markFirst NOTIFY marksChanged)
    Q_PROPERTY(int priority MEMBER m_priority)                    // higher is drawn sooner
    // what the texture holds at the moment
    Q_PROPERTY(int shownPage MEMBER m_shownPage NOTIFY shown)
    Q_PROPERTY(QRectF shownRegion MEMBER m_shownRegion NOTIFY shown)
public:
    PageTexture();
signals:
    void marksChanged();
    void changed();
    void shown();
private:
    void start();
    QString m_path;
    int m_page = 0, m_pixels = 1200, m_priority = 0, m_shownPage = 0;
    qreal m_aspect = 0.77;
    QRectF m_region{ 0, 0, 1, 1 }, m_shownRegion;
    QVariantList m_marks;
    bool m_queued = false, m_markFirst = false;
    std::shared_ptr<std::atomic_int> m_serial = std::make_shared<std::atomic_int>(0);
};

// Chapters and text search for the open book
class PdfText : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString path READ path WRITE setPath NOTIFY pathChanged)
    Q_PROPERTY(QVariantList chapters MEMBER m_chapters NOTIFY chaptersChanged)   // [{title, page}], in page order
    Q_PROPERTY(QString query MEMBER m_query NOTIFY hitsChanged)
    Q_PROPERTY(int count READ count NOTIFY hitsChanged)
    Q_PROPERTY(int current MEMBER m_current NOTIFY hitsChanged)                  // -1 = none yet
    Q_PROPERTY(bool searching MEMBER m_searching NOTIFY hitsChanged)
    Q_PROPERTY(int version MEMBER m_version NOTIFY hitsChanged)
public:
    struct Hit { int page; QRectF at; };
    ~PdfText() override { ++*m_serial; }
    QString path() const { return m_path; }
    void setPath(const QString &p);
    int count() const { return int(m_hits.size()); }
    // Looks through the whole PDF starting at a page. Lower case finds both; any capital makes it exact.
    Q_INVOKABLE void find(const QString &text, int fromPage);
    Q_INVOKABLE void clear();
    Q_INVOKABLE bool step(int by);                       // next or previous hit, wrapping round
    Q_INVOKABLE int page() const { return m_current >= 0 ? m_hits[m_current].page : 0; }
    Q_INVOKABLE QRectF where() const { return m_current >= 0 ? m_hits[m_current].at : QRectF(); }
    Q_INVOKABLE QVariantList marks(int page) const;      // current hit first
    Q_INVOKABLE bool holdsCurrent(int page) const { return m_current >= 0 && m_hits[m_current].page == page; }
signals:
    void pathChanged();
    void chaptersChanged();
    void hitsChanged();
    void found();                                        // the first hit
    void finished();
private:
    QString m_path, m_query;
    QVariantList m_chapters;
    std::vector<Hit> m_hits;                             // in reading order
    int m_current = -1, m_version = 0;
    bool m_searching = false;
    std::shared_ptr<std::atomic_int> m_serial = std::make_shared<std::atomic_int>(0), m_book = std::make_shared<std::atomic_int>(0);
};
