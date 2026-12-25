// The books on the desk, and where you were in every book you have opened
#pragma once
#include "pdf.h"
#include <QAbstractListModel>
#include <QJsonObject>
#include <QTimer>

class Library : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(QString selected MEMBER m_selected WRITE select NOTIFY selectedChanged)   // path of the book in front of you
public:
    static constexpr int Room = 24;                      // how many books fit on the desk
    enum Role { PathRole = Qt::UserRole + 1, TitleRole, PagesRole, CmRole, ErrorRole, LockedRole, PileRole };
    explicit Library(const QString &file, QObject *parent = nullptr);
    ~Library() override { if (m_saver.isActive()) save(); }
    int rowCount(const QModelIndex &parent = {}) const override { return parent.isValid() ? 0 : count(); }
    int count() const { return int(m_books.size()); }
    QVariant data(const QModelIndex &i, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Puts a PDF on the desk, or finds it there. arrived() follows once it has been looked at.
    Q_INVOKABLE void add(const QString &path, bool open = false);
    Q_INVOKABLE void remove(const QString &path);        // off the desk only: the file and your place are kept
    Q_INVOKABLE bool undoRemove();
    Q_INVOKABLE bool unlock(const QString &path, const QString &password);
    Q_INVOKABLE int indexOf(const QString &path) const;
    Q_INVOKABLE QVariantMap get(int row) const;
    void select(const QString &path);
    // Free-form notes about a book: page, zoom, dark...
    Q_INVOKABLE QVariantMap place(const QString &path) const { return m_places.value(path).toObject().toVariantMap(); }
    Q_INVOKABLE void setPlace(const QString &path, const QVariantMap &place);
    // Every PDF in your home folder, newest first: [{path, name, folder, when}]. The answer comes with pdfsFound().
    Q_INVOKABLE void lookForPdfs();
signals:
    void countChanged();
    void selectedChanged();
    void arrived(const QString &path, bool open);
    void crowdedOut(const QString &title);
    void pdfsFound(const QVariantList &files);
private:
    struct Book { QString path; PdfFacts facts; int pile = 0; qint64 stamp = 0, opened = 0; };
    void check(int row);                                 // look at the file again in the background
    void insert(int row, Book b);
    void take(int row);
    void save();
    void saveSoon() { m_saver.start(400); }
    QString m_file, m_selected;
    std::vector<Book> m_books;                           // in each pile, later = higher
    std::vector<std::pair<int, Book>> m_removed;
    QJsonObject m_places;
    QTimer m_saver;
};
