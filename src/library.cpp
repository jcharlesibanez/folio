#include "library.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QPointer>
#include <QSaveFile>
#include <QThreadPool>
#include <algorithm>
#include <array>

namespace {
qint64 stampOf(const QString &path) { const QFileInfo f(path); return f.isFile() ? f.lastModified().toMSecsSinceEpoch() : 0; }
}

Library::Library(const QString &file, QObject *parent) : QAbstractListModel(parent), m_file(file)
{
    m_saver.setSingleShot(true);
    connect(&m_saver, &QTimer::timeout, this, &Library::save);
    QFile f(file);
    if (!f.open(QIODevice::ReadOnly)) return;
    QJsonParseError bad;
    const auto o = QJsonDocument::fromJson(f.readAll(), &bad).object();
    if (bad.error != QJsonParseError::NoError) {         // keep a damaged file rather than write over it
        f.close();
        QFile::remove(file + ".damaged");
        QFile::rename(file, file + ".damaged");
        return;
    }
    m_places = o["places"].toObject();
    for (const auto &v : o["books"].toArray()) {
        const auto b = v.toObject();
        Book k;
        k.path = b["path"].toString();
        if (k.path.isEmpty() || indexOf(k.path) >= 0 || count() >= Room) continue;
        k.facts.title = b["title"].toString(QFileInfo(k.path).completeBaseName());
        k.facts.error = b["error"].toString();
        k.facts.locked = b["locked"].toBool();
        k.facts.pages = std::max(0, b["pages"].toInt());
        const double w = b["w"].toDouble(), h = b["h"].toDouble();
        if (w > 0.1 && h > 0.1) k.facts.cm = { w, h };
        k.pile = std::clamp(b["pile"].toInt(), 0, 2);
        k.stamp = b["stamp"].toInteger();
        k.opened = b["opened"].toInteger();
        m_books.push_back(k);
    }
    m_selected = o["selected"].toString();
    if (indexOf(m_selected) < 0) m_selected = m_books.empty() ? QString() : m_books.front().path;
    for (int k = 0; k < count(); ++k) check(k);
}

QVariant Library::data(const QModelIndex &i, int role) const
{
    if (i.row() < 0 || i.row() >= count()) return {};
    const Book &b = m_books[i.row()];
    switch (role) {
    case PathRole: return b.path;
    case TitleRole: return b.facts.title;
    case PagesRole: return b.facts.pages;
    case CmRole: return b.facts.cm;
    case ErrorRole: return b.facts.error;
    case LockedRole: return b.facts.locked;
    case PileRole: return b.pile;
    }
    return {};
}

QHash<int, QByteArray> Library::roleNames() const
{
    return { { PathRole, "path" }, { TitleRole, "title" }, { PagesRole, "pages" }, { CmRole, "pageCm" }, { ErrorRole, "error" }, { LockedRole, "locked" }, { PileRole, "pile" } };
}

int Library::indexOf(const QString &path) const
{
    for (int k = 0; k < count(); ++k) if (m_books[k].path == path) return k;
    return -1;
}

QVariantMap Library::get(int row) const
{
    QVariantMap m;
    if (row < 0 || row >= count()) return m;
    const auto names = roleNames();
    for (auto it = names.cbegin(); it != names.cend(); ++it) m[QString::fromLatin1(it.value())] = data(index(row), it.key());
    return m;
}

void Library::check(int row)
{
    QThreadPool::globalInstance()->start([self = QPointer(this), path = m_books[row].path, was = m_books[row].stamp, had = m_books[row].facts.error.isEmpty()] {
        const qint64 now = stampOf(path);
        if (now == was && had) return;
        const PdfFacts f = probePdf(path);
        QMetaObject::invokeMethod(qApp, [=] {
            const int k = self ? self->indexOf(path) : -1;
            if (k < 0) return;
            const auto old = self->m_books[k].facts;
            self->m_books[k].facts = f;
            if (f.pages == 0 && old.pages > 0) { self->m_books[k].facts.cm = old.cm; self->m_books[k].facts.title = old.title; }
            self->m_books[k].stamp = now;
            emit self->dataChanged(self->index(k), self->index(k));
            self->saveSoon();
        });
    });
}

void Library::add(const QString &given, bool open)
{
    const QFileInfo fi(given);
    const QString path = fi.canonicalFilePath().isEmpty() ? fi.absoluteFilePath() : fi.canonicalFilePath();
    if (const int k = indexOf(path); k >= 0) { check(k); emit arrived(path, open); return; }
    QThreadPool::globalInstance()->start([self = QPointer(this), path, open] {
        const PdfFacts f = probePdf(path);
        const qint64 stamp = stampOf(path);
        QMetaObject::invokeMethod(qApp, [=] {
            if (!self) return;
            if (self->indexOf(path) < 0) {
                while (self->count() >= Room) {          // clear away whatever was opened longest ago
                    int oldest = -1;
                    for (int k = 0; k < self->count(); ++k)
                        if (self->m_books[k].path != self->m_selected && (oldest < 0 || self->m_books[k].opened < self->m_books[oldest].opened)) oldest = k;
                    emit self->crowdedOut(self->m_books[oldest].facts.title);
                    self->take(oldest);
                }
                Book b;
                b.path = path; b.facts = f; b.stamp = stamp; b.opened = QDateTime::currentMSecsSinceEpoch();
                std::array<int, 3> depth{};
                for (const auto &k : self->m_books) ++depth[k.pile];
                for (int p : { 1, 0, 2 }) if (p == 1 || depth[p] < depth[b.pile]) b.pile = p;    // the lowest pile, middle first
                self->insert(self->count(), b);
            }
            emit self->arrived(path, open);
        });
    });
}

void Library::insert(int row, Book b)
{
    beginInsertRows({}, row, row);
    m_books.insert(m_books.begin() + row, std::move(b));
    endInsertRows();
    emit countChanged();
    saveSoon();
}

void Library::take(int row)
{
    beginRemoveRows({}, row, row);
    m_books.erase(m_books.begin() + row);
    endRemoveRows();
    emit countChanged();
    saveSoon();
}

void Library::remove(const QString &path)
{
    const int k = indexOf(path);
    if (k < 0) return;
    m_removed.emplace_back(k, m_books[k]);
    if (m_selected == path) {
        const int next = k + 1 < count() ? k + 1 : k - 1;
        select(next >= 0 ? m_books[next].path : QString());
    }
    take(k);
}

bool Library::undoRemove()
{
    if (m_removed.empty()) return false;
    auto [row, b] = m_removed.back();
    m_removed.pop_back();
    if (indexOf(b.path) >= 0 || count() >= Room) return false;
    const QString path = b.path;
    insert(std::min(row, count()), std::move(b));
    select(path);
    return true;
}

bool Library::unlock(const QString &path, const QString &password)
{
    const int k = indexOf(path);
    if (k < 0 || !unlockPdf(path, password)) return false;
    m_books[k].facts = probePdf(path);
    m_books[k].facts.locked = true;                      // the password is not kept, so it will be asked for next time
    emit dataChanged(index(k), index(k));
    return m_books[k].facts.error.isEmpty();
}

void Library::select(const QString &path)
{
    if (path == m_selected) return;
    m_selected = path;
    if (const int k = indexOf(path); k >= 0) m_books[k].opened = QDateTime::currentMSecsSinceEpoch();
    emit selectedChanged();
    saveSoon();
}

void Library::setPlace(const QString &path, const QVariantMap &place)
{
    m_places[path] = QJsonObject::fromVariantMap(place);
    saveSoon();
}

void Library::save()
{
    m_saver.stop();
    QJsonArray books;
    for (const Book &b : m_books) {
        QJsonObject o{ { "path", b.path }, { "title", b.facts.title }, { "pages", b.facts.pages }, { "w", b.facts.cm.width() }, { "h", b.facts.cm.height() },
                       { "pile", b.pile }, { "stamp", b.stamp }, { "opened", b.opened } };
        if (b.facts.locked) { o["error"] = tr("This PDF needs a password"); o["locked"] = true; }
        else if (!b.facts.error.isEmpty()) o["error"] = b.facts.error;
        books << o;
    }
    QDir().mkpath(QFileInfo(m_file).path());
    QSaveFile f(m_file);                                 // written beside the old one, then swapped in
    if (!f.open(QIODevice::WriteOnly)) return;
    f.write(QJsonDocument(QJsonObject{ { "books", books }, { "places", m_places }, { "selected", m_selected } }).toJson());
    f.commit();
}

void Library::lookForPdfs()
{
    QThreadPool::globalInstance()->start([self = QPointer(this)] {
        struct Found { QString path; QDateTime when; };
        std::vector<Found> all;
        static const QStringList skip{ "node_modules", "__pycache__", "venv", "site-packages", "target", "snap" };
        QStringList folders{ QDir::homePath() };
        const QString home = QDir::homePath() + '/';
        for (int seen = 0; !folders.isEmpty() && seen < 60000; ++seen) {
            const QDir d(folders.takeFirst());
            for (const auto &f : d.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot | QDir::NoSymLinks)) {   // hidden folders are left out
                if (f.isDir()) { if (!skip.contains(f.fileName())) folders << f.filePath(); }
                else if (f.suffix().compare(QLatin1String("pdf"), Qt::CaseInsensitive) == 0) all.push_back({ f.filePath(), f.lastModified() });
            }
        }
        std::sort(all.begin(), all.end(), [](const Found &a, const Found &b) { return a.when > b.when; });
        QVariantList out;
        for (const auto &f : all) {
            const QFileInfo fi(f.path);
            QString folder = fi.path() + '/';
            if (folder.startsWith(home)) folder = "~/" + folder.mid(home.size());
            out << QVariantMap{ { "path", f.path }, { "name", fi.completeBaseName() }, { "folder", folder }, { "when", f.when.toString("d MMM yyyy") } };
        }
        QMetaObject::invokeMethod(qApp, [=] { if (self) emit self->pdfsFound(out); });
    });
}
