#include "pdf.h"
#include <QFileInfo>
#include <QCoreApplication>
#include <QMutex>
#include <QPainter>
#include <QPointer>
#include <QRegularExpression>
#include <QThread>
#include <QThreadPool>
#include <QHash>
#include <QMap>
#include <algorithm>
#include <cmath>
#include <utility>
#include <poppler-qt6.h>

namespace {
QMutex passwordLock;
QHash<QString, QByteArray> passwords;

std::unique_ptr<Poppler::Document> loadAny(const QString &path)     // may come back locked
{
    QByteArray pw;
    { QMutexLocker lock(&passwordLock); pw = passwords.value(path); }
    return Poppler::Document::load(path, pw, pw);
}
}

std::unique_ptr<Poppler::Document> openPdf(const QString &path)
{
    auto doc = loadAny(path);
    if (!doc || doc->isLocked()) return nullptr;
    doc->setRenderHint(Poppler::Document::Antialiasing);
    doc->setRenderHint(Poppler::Document::TextAntialiasing);
    return doc;
}

bool unlockPdf(const QString &path, const QString &password)
{
    for (const QByteArray &pw : { password.toUtf8(), password.toLatin1() }) {
        const auto doc = Poppler::Document::load(path, pw, pw);
        if (!doc || doc->isLocked()) continue;
        QMutexLocker lock(&passwordLock);
        passwords.insert(path, pw);
        return true;
    }
    return false;
}

PdfFacts probePdf(const QString &path)
{
    PdfFacts f;
    f.title = QFileInfo(path).completeBaseName();
    if (!QFileInfo(path).isFile()) { f.error = QObject::tr("This file is no longer where it was"); return f; }
    const auto doc = loadAny(path);
    if (!doc) { f.error = QObject::tr("This file could not be read as a PDF"); return f; }
    if (doc->isLocked()) { f.locked = true; f.error = QObject::tr("This PDF needs a password"); return f; }
    f.pages = doc->numPages();
    if (f.pages < 1) { f.error = QObject::tr("This PDF has no pages"); return f; }
    if (const auto page = doc->page(0); page && !page->pageSizeF().isEmpty()) f.cm = page->pageSizeF() * (2.54 / 72);
    // The PDF's own title, unless it is the sort of thing programs leave behind
    static const QRegularExpression junk("^(untitled|microsoft word|slide ?\\d*|document\\d*|.*\\.(docx?|pptx?|tex|dvi|indd|pages|odt|pdf))\\b", QRegularExpression::CaseInsensitiveOption);
    const auto t = doc->info(QStringLiteral("Title")).simplified();
    if (t.size() > 3 && !junk.match(t).hasMatch()) f.title = t;
    return f;
}

namespace {
QImage titleCover(QImage out, const QString &title)
{
    QPainter p(&out);
    p.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    const double w = out.width(), h = out.height();
    p.setPen(QPen(QColor(120, 14, 14), w * 0.004));
    p.drawRect(QRectF(w * 0.07, w * 0.07, w * 0.86, h - w * 0.14));
    QFont f(QStringLiteral("Noto Serif"));
    f.setPixelSize(int(w * 0.075));
    p.setFont(f);
    p.setPen(QColor(40, 14, 12));
    p.drawText(QRectF(w * 0.13, h * 0.2, w * 0.74, h * 0.5), Qt::AlignHCenter | Qt::TextWrapAnywhere | Qt::TextWordWrap, title);
    return out;
}

QImage renderCover(const QString &path, const QString &title, bool blank, double aspect, int width)
{
    const int w = width > 0 ? width : 1024;
    QImage out(w, qRound(w / aspect), QImage::Format_RGB32);
    out.fill(QColor(236, 230, 218));
    const auto doc = blank ? nullptr : openPdf(path);
    const auto page = doc ? doc->page(0) : nullptr;
    if (!page || page->pageSizeF().isEmpty()) return titleCover(out, title);
    const QSizeF pt = page->pageSizeF();
    const double s = qMin(out.width() / pt.width(), out.height() / pt.height());
    const QImage img = page->renderToImage(72 * s, 72 * s);
    if (img.isNull()) return out;
    // Continue the page's own edge colour where the panel is a different shape
    qint64 r = 0, g = 0, b = 0, n = 0;
    for (int x = 0; x < img.width(); x += 4)
        for (int y : { 1, img.height() - 2 }) { const QRgb c = img.pixel(x, qBound(0, y, img.height() - 1)); r += qRed(c); g += qGreen(c); b += qBlue(c); ++n; }
    if (n) out.fill(QColor(r / n, g / n, b / n));
    QPainter p(&out);
    p.drawImage((out.width() - img.width()) / 2, (out.height() - img.height()) / 2, img);
    return out;
}

}

CoverTexture::CoverTexture()
{
    // several properties usually change together; render once
    connect(this, &CoverTexture::changed, this, [this] {
        if (std::exchange(m_queued, true)) return;
        QMetaObject::invokeMethod(this, [this] { m_queued = false; start(); }, Qt::QueuedConnection);
    });
}

void CoverTexture::start()
{
    const int serial = ++m_serial;
    if (m_path.isEmpty() || m_aspect <= 0) return;
    QThreadPool::globalInstance()->start([self = QPointer(this), serial, path = m_path, title = m_title, blank = m_blank, aspect = m_aspect, px = m_pixels] {
        const QImage img = renderCover(path, title, blank, aspect, px).convertToFormat(QImage::Format_RGBA8888);
        QMetaObject::invokeMethod(qApp, [=] {
            if (!self || self->m_serial != serial) return;
            self->setSize(img.size());
            self->setFormat(QQuick3DTextureData::RGBA8);
            self->setHasTransparency(false);
            self->setTextureData(QByteArray(reinterpret_cast<const char *>(img.constBits()), img.sizeInBytes()));
            self->update();
            self->m_ready = true;
            emit self->readyChanged();
        });
    });
}

// ---- pages ----

namespace {
QThreadPool &pagePool()
{
    static QThreadPool pool;
    static const bool once = [] { pool.setMaxThreadCount(qBound(2, QThread::idealThreadCount() / 3, 4)); return true; }();
    Q_UNUSED(once)
    return pool;
}

// Poppler documents may only be used by one thread at a time, so each busy thread borrows its own
class Documents
{
public:
    std::unique_ptr<Poppler::Document> borrow(const QString &path)
    {
        {
            QMutexLocker lock(&m);
            if (path != current) { idle.clear(); current = path; }
            if (!idle.empty()) { auto d = std::move(idle.back()); idle.pop_back(); return d; }
        }
        return openPdf(path);
    }
    void giveBack(const QString &path, std::unique_ptr<Poppler::Document> d)
    {
        QMutexLocker lock(&m);
        if (path == current) idle.push_back(std::move(d));
    }
private:
    QMutex m;
    QString current;
    std::vector<std::unique_ptr<Poppler::Document>> idle;
};
Documents &documents() { static Documents d; return d; }

QImage renderPage(Poppler::Document &doc, int number, double aspect, int pixels, const QRect &part, const QVariantList &marks, bool first)
{
    QImage out(part.size(), QImage::Format_RGBA8888);
    out.fill(Qt::white);
    const auto page = doc.page(number - 1);
    if (!page) return out;
    const QSizeF paper(pixels, pixels / aspect), pt = page->pageSizeF();
    if (pt.isEmpty()) return out;
    const double s = qMin(paper.width() / pt.width(), paper.height() / pt.height());
    const QRect whole(qRound((paper.width() - pt.width() * s) / 2), qRound((paper.height() - pt.height() * s) / 2), qRound(pt.width() * s), qRound(pt.height() * s));
    const QRect want = part & whole;
    if (want.isEmpty()) return out;
    const QImage img = page->renderToImage(72 * s, 72 * s, want.x() - whole.x(), want.y() - whole.y(), want.width(), want.height());
    if (img.isNull()) return out;
    QPainter p(&out);
    p.drawImage(want.topLeft() - part.topLeft(), img);
    // Search hits, as if gone over with a red highlighter
    p.setRenderHint(QPainter::Antialiasing);
    for (int k = 0; k < marks.size(); ++k) {
        const QRectF m = marks[k].toRectF();
        const QRectF at = QRectF(whole.x() + m.x() * whole.width() - part.x(), whole.y() + m.y() * whole.height() - part.y(), m.width() * whole.width(), m.height() * whole.height())
                              .adjusted(-pixels * 0.002, -pixels * 0.001, pixels * 0.002, pixels * 0.001);
        const bool now = first && k == 0;
        p.setPen(now ? QPen(QColor(200, 0, 0), qMax(1.0, pixels * 0.0016)) : QPen(Qt::NoPen));
        p.setBrush(now ? QColor(255, 40, 30, 120) : QColor(255, 90, 60, 70));
        p.drawRoundedRect(at, pixels * 0.002, pixels * 0.002);
    }
    return out;
}
}

PageTexture::PageTexture()
{
    const auto redraw = [this] {
        ++*m_serial;                             // whatever is being drawn is out of date
        if (std::exchange(m_queued, true)) return;
        QMetaObject::invokeMethod(this, [this] { m_queued = false; start(); }, Qt::QueuedConnection);
    };
    connect(this, &PageTexture::changed, this, redraw);
    connect(this, &PageTexture::marksChanged, this, redraw);
}

void PageTexture::start()
{
    if (m_path.isEmpty() || m_page < 1 || m_aspect <= 0 || m_region.isEmpty()) return;
    const QSize full(m_pixels, qRound(m_pixels / m_aspect));
    QRect part = QRectF(m_region.x() * full.width(), m_region.y() * full.height(), m_region.width() * full.width(), m_region.height() * full.height()).toAlignedRect() & QRect({}, full);
    if (part.isEmpty()) return;
    // Qt reuses a texture of the same size and leaves the old picture in its smaller mip levels, so the previous
    // page would show through faintly. One row less makes it start afresh.
    if (part.size() == this->size() && part.height() > 1) part.setHeight(part.height() - 1);
    const int serial = *m_serial;
    pagePool().start([self = QPointer(this), live = m_serial, serial, path = m_path, page = m_page, aspect = m_aspect, px = m_pixels, marks = m_marks, first = m_markFirst, part, full] {
        if (*live != serial) return;
        auto doc = documents().borrow(path);
        if (!doc) return;
        const QImage img = renderPage(*doc, page, aspect, px, part, marks, first);
        documents().giveBack(path, std::move(doc));
        if (*live != serial) return;
        const QByteArray bytes(reinterpret_cast<const char *>(img.constBits()), img.sizeInBytes());
        const QSize size = img.size();
        QMetaObject::invokeMethod(qApp, [=] {
            if (!self || *live != serial) return;
            self->setSize(size);
            self->setFormat(QQuick3DTextureData::RGBA8);
            self->setHasTransparency(false);
            self->setTextureData(bytes);
            self->update();
            self->m_shownPage = page;
            self->m_shownRegion = QRectF(double(part.x()) / full.width(), double(part.y()) / full.height(), double(part.width()) / full.width(), double(part.height()) / full.height());
            emit self->shown();
        });
    }, m_priority);
}

// ---- chapters and search ----

void PdfText::setPath(const QString &p)
{
    if (p == m_path) return;
    m_path = p;
    m_chapters.clear();
    clear();
    const int book = ++*m_book;
    emit pathChanged();
    emit chaptersChanged();
    if (p.isEmpty()) return;
    QThreadPool::globalInstance()->start([self = QPointer(this), live = m_book, book, p] {
        const auto doc = openPdf(p);
        if (!doc) return;
        // Chapters are the top of the outline, or the next level down if the top is only a few parts
        QMap<int, QString> found;
        const auto take = [&](const Poppler::OutlineItem &o) {
            const auto d = o.destination();
            if (d && d->pageNumber() >= 1 && d->pageNumber() <= doc->numPages() && !found.contains(d->pageNumber())) found.insert(d->pageNumber(), o.name().simplified());
        };
        const auto top = doc->outline();
        for (const auto &o : top) take(o);
        if (found.size() < 6) for (const auto &o : top) if (o.hasChildren()) for (const auto &c : o.children()) take(c);
        QVariantList list;
        for (auto it = found.cbegin(); it != found.cend(); ++it) list << QVariantMap{ { "page", it.key() }, { "title", it.value() } };
        QMetaObject::invokeMethod(qApp, [=] {
            if (!self || *live != book) return;
            self->m_chapters = list;
            emit self->chaptersChanged();
        });
    });
}

void PdfText::clear()
{
    ++*m_serial;
    m_hits.clear();
    m_query.clear();
    m_current = -1;
    m_searching = false;
    ++m_version;
    emit hitsChanged();
}

void PdfText::find(const QString &text, int fromPage)
{
    clear();
    if (text.trimmed().isEmpty() || m_path.isEmpty()) return;
    m_query = text;
    m_searching = true;
    emit hitsChanged();
    const int serial = *m_serial;
    QThreadPool::globalInstance()->start([self = QPointer(this), live = m_serial, serial, path = m_path, text, fromPage] {
        const auto doc = openPdf(path);
        const int n = doc ? doc->numPages() : 0;
        Poppler::Page::SearchFlags flags = Poppler::Page::IgnoreDiacritics;
        if (text == text.toLower()) flags |= Poppler::Page::IgnoreCase;
        for (int k = 0; k < n && *live == serial; ++k) {
            const int number = (qBound(1, fromPage, n) - 1 + k) % n + 1;
            const auto page = doc->page(number - 1);
            if (!page) continue;
            const QSizeF pt = page->pageSizeF();
            std::vector<Hit> hits;
            for (const QRectF &r : page->search(text, flags)) hits.push_back({ number, QRectF(r.x() / pt.width(), r.y() / pt.height(), r.width() / pt.width(), r.height() / pt.height()).normalized() });
            if (hits.empty()) continue;
            std::stable_sort(hits.begin(), hits.end(), [](const Hit &a, const Hit &b) { return std::abs(a.at.y() - b.at.y()) > 0.004 ? a.at.y() < b.at.y() : a.at.x() < b.at.x(); });
            QMetaObject::invokeMethod(qApp, [=] {
                if (!self || *live != serial) return;
                auto &all = self->m_hits;
                const auto at = std::upper_bound(all.begin(), all.end(), number, [](int page, const Hit &h) { return page < h.page; });
                const int index = int(at - all.begin());
                all.insert(at, hits.begin(), hits.end());
                const bool first = self->m_current < 0;
                if (first) self->m_current = 0;
                else if (index <= self->m_current) self->m_current += int(hits.size());
                ++self->m_version;
                emit self->hitsChanged();
                if (first) emit self->found();
            });
        }
        QMetaObject::invokeMethod(qApp, [=] {
            if (!self || *live != serial) return;
            self->m_searching = false;
            emit self->hitsChanged();
            emit self->finished();
        });
    });
}

bool PdfText::step(int by)
{
    if (m_hits.empty()) return false;
    m_current = (m_current + by + count()) % count();
    ++m_version;
    emit hitsChanged();
    return true;
}

QVariantList PdfText::marks(int page) const
{
    QVariantList l;
    for (int k = 0; k < count(); ++k) {
        if (m_hits[k].page != page) continue;
        if (k == m_current) l.prepend(m_hits[k].at); else l.append(m_hits[k].at);
    }
    return l;
}
