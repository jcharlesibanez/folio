#include "book.h"
#include <QtMath>
#include <algorithm>
#include <cmath>

namespace {
constexpr int Along = 56;                  // steps along a leaf
double smooth(double a, double b, double x) { x = std::clamp((x - a) / (b - a), 0.0, 1.0); return x * x * (3 - 2 * x); }
double smoother(double x) { x = std::clamp(x, 0.0, 1.0); return x * x * x * (x * (x * 6 - 15) + 10); }
double mix(double a, double b, double t) { return a + (b - a) * t; }
QPointF rotated(QPointF p, double a) { const double c = std::cos(a), s = std::sin(a); return { p.x() * c - p.y() * s, p.x() * s + p.y() * c }; }

// A leaf bends by phi over a length of k * p, where p is its height in the stack. This finds k such that
// it comes to rest exactly p above the board.
double bendLength(double phi)
{
    double sum = 0;
    constexpr int n = 24;
    for (int k = 0; k < n; ++k) { const double u = (k + 0.5) / n; sum += std::sin(phi * (1 - u) * (1 - u)); }
    return std::abs(sum) < 1e-9 ? 0 : (1 - std::cos(phi)) / (sum / n);
}
}

const std::vector<double> &BookModel::samples()
{
    static const std::vector<double> s = [] {
        std::vector<double> v;
        for (int k = 0; k <= Along; ++k) v.push_back(std::pow(double(k) / Along, 1.6));
        return v;
    }();
    return s;
}

void BookModel::setPages(int v)
{
    if (v == m_pages) return;
    m_pages = v;
    m_air.clear();
    m_held = -1;
    m_landed = m_goal = m_turned = 0;
    emit sheetsChanged();
    emit goalChanged();
    resized();
}

void BookModel::resized() { emit sizeChanged(); pose(); }

void BookModel::setGoal(int g)
{
    g = std::clamp(g, 0, sheets());
    if (g == m_goal) return;
    m_goal = g;
    const int way = std::abs(m_goal - m_turned);
    m_clump = way <= 6 ? 1 : (way + 5) / 6;       // six clumps, however far
    emit goalChanged();
    emit sheetsChanged();
}

int BookModel::clump(int from) const { return std::min(m_clump, std::abs(m_goal - from)); }

int BookModel::freeSlot() const
{
    for (int k = 0; k < MaxAir; ++k) if (!inSlot(k)) return k;
    return 0;
}

const BookModel::Flight *BookModel::inSlot(int slot) const
{
    for (const auto &f : m_air) if (f.slot == slot) return &f;
    return nullptr;
}

QVariantList BookModel::pagesAhead() const
{
    QVariantList l;
    for (int at = m_turned; at != m_goal;) {
        const int n = clump(at), to = at + (m_goal > at ? n : -n);
        l << 2 * at << 2 * at + 1 << 2 * to << 2 * to + 1;
        at = to;
    }
    return l;
}

bool BookModel::grab(int dir)
{
    if (m_held >= 0 || m_open < 1 || int(m_air.size()) >= MaxAir) return false;
    const int sheet = dir > 0 ? m_turned : m_turned - 1;
    if (sheet < 0 || sheet >= sheets() || m_goal != m_turned) return false;
    const auto it = std::find_if(m_air.begin(), m_air.end(), [&](const Flight &f) { return f.sheet == sheet && f.count == 1; });
    if (it == m_air.end()) {
        if (dir > 0 ? sheet != resting() : sheet != m_landed - 1) return false;
        const int slot = freeSlot();
        if (dir > 0) m_air.push_back({ sheet, 0, 0, true, 1, slot });
        else { m_air.insert(m_air.begin(), { sheet, 1, 0, false, 1, slot }); --m_landed; }
    }
    m_held = sheet;
    m_pull = dir > 0 ? 0 : 1;
    m_still = false;
    m_turned = m_goal = sheet + (dir > 0 ? 1 : 0);
    emit goalChanged();
    emit sheetsChanged();
    return true;
}

void BookModel::drag(double x)
{
    const Flight *f = flight(m_held);
    if (!f) return;
    double lo = 0, hi = 1;                               // the corner only ever moves left as t grows
    for (int k = 0; k < 14; ++k) {
        Flight g = *f;
        g.t = (lo + hi) / 2;
        (flying(g, 1).back().x() > x ? lo : hi) = g.t;
    }
    m_pull = (lo + hi) / 2;
    m_still = false;
    emit sheetsChanged();
}

QPointF BookModel::corner(double t) const
{
    Flight f{ std::clamp(m_held >= 0 ? m_held : m_landed, 0, std::max(0, sheets() - 1)) };
    f.t = std::clamp(t, 0.0, 1.0);
    return flying(f, 1).back();
}

void BookModel::letGo(double speed)
{
    const auto it = std::find_if(m_air.begin(), m_air.end(), [&](const Flight &f) { return f.sheet == m_held; });
    m_held = -1;
    if (it == m_air.end()) return;
    it->forward = speed < -25 || (speed < 25 && it->t > 0.45);
    m_turned = m_goal = it->forward ? it->end() : it->sheet;
    emit goalChanged();
    emit sheetsChanged();
}

void BookModel::jump(int sheet)
{
    m_air.clear();
    m_held = -1;
    m_landed = m_turned = m_goal = std::clamp(sheet, 0, sheets());
    emit sheetsChanged();
    emit goalChanged();
    pose();
}

void BookModel::hold(int sheet, double t)
{
    if (sheet < 0 || sheet >= sheets()) return;
    jump(sheet);
    m_air = { { sheet, std::clamp(t, 0.0, 1.0) } };
    m_turned = m_goal = sheet + 1;
    emit goalChanged();
    emit sheetsChanged();
    pose();
}

const BookModel::Flight *BookModel::flight(int sheet) const
{
    for (const auto &f : m_air) if (f.sheet == sheet) return &f;
    return nullptr;
}

bool BookModel::canLaunch(bool forward) const
{
    if (m_air.empty()) return true;
    if (int(m_air.size()) >= MaxAir) return false;
    return forward ? m_air.back().t > 0.13 : m_air.front().t < 0.87;
}

void BookModel::advance(double dt)
{
    dt = std::clamp(dt, 0.0, 0.05);
    // send up, or turn round, the next leaf that is on the wrong side
    if (m_held >= 0) {
    } else if (m_goal > m_turned) {
        const auto it = std::find_if(m_air.begin(), m_air.end(), [&](const Flight &f) { return f.sheet == m_turned; });
        if (it != m_air.end()) { if (it->end() <= m_goal) { it->forward = true; m_turned = it->end(); } }      // a clump can only be split once it is down
        else if (canLaunch(true)) { const int n = clump(m_turned), slot = freeSlot(); m_air.push_back({ m_turned, 0, 0, true, n, slot }); m_turned += n; }
    } else if (m_goal < m_turned) {
        const auto it = std::find_if(m_air.begin(), m_air.end(), [&](const Flight &f) { return f.end() == m_turned; });
        if (it != m_air.end()) { if (it->sheet >= m_goal) { it->forward = false; m_turned = it->sheet; } }
        else if (canLaunch(false)) { const int n = clump(m_turned), slot = freeSlot(); m_air.insert(m_air.begin(), { m_turned - n, 1, 0, false, n, slot }); m_turned -= n; m_landed -= n; }
    }
    const double pace = (1 + 0.13 * std::max(0, int(m_air.size()) - 1)) / 0.95;
    for (auto &f : m_air) {
        if (f.sheet == m_held) {                         // follows your hand, a moment behind
            const double was = f.t;
            f.t += (m_pull - f.t) * (1 - std::exp(-dt * 22));
            f.v = 0;
            m_still = std::abs(f.t - was) < 1e-4;
            continue;
        }
        const double left = f.forward ? 1 - f.t : f.t;
        // gathers speed as it is picked up, and settles on a cushion of air
        const double want = (f.forward ? 1 : -1) * pace * std::clamp(left / 0.30, 0.28, 1.0);
        f.v += (want - f.v) * (1 - std::exp(-dt * 8));
        f.t = std::clamp(f.t + f.v * dt, 0.0, 1.0);
    }
    // leaves never pass through each other
    constexpr double gap = 0.05;
    for (size_t k = 0; k < m_air.size(); ++k) {
        if (m_air[k].sheet != m_held) continue;
        if (k + 1 < m_air.size()) m_air[k].t = std::max(m_air[k].t, m_air[k + 1].t + gap);
        if (k > 0) m_air[k].t = std::min(m_air[k].t, m_air[k - 1].t - gap);
        m_air[k].t = std::clamp(m_air[k].t, 0.0, 1.0);
    }
    for (size_t k = 1; k < m_air.size(); ++k)
        if (m_air[k].forward && m_air[k].t > m_air[k - 1].t - gap) m_air[k].t = std::max(0.0, m_air[k - 1].t - gap);
    for (size_t k = m_air.size(); k-- > 1;)
        if (!m_air[k - 1].forward && m_air[k - 1].t < m_air[k].t + gap) m_air[k - 1].t = std::min(1.0, m_air[k].t + gap);
    while (!m_air.empty() && m_air.front().sheet != m_held && m_air.front().forward && m_air.front().t >= 1) { m_landed = m_air.front().end(); m_air.erase(m_air.begin()); }
    while (!m_air.empty() && m_air.back().sheet != m_held && !m_air.back().forward && m_air.back().t <= 0) m_air.pop_back();
    emit sheetsChanged();
    pose();
}

void BookModel::pose()
{
    const double d = sheetDepth();
    // The stacks take up a leaf's thickness as it lands and let go of it as it lifts, so nothing jumps
    double turned = m_landed;
    for (const auto &f : m_air) turned += f.count * smoother(f.t);
    tL = d * (m_landed + (m_air.empty() ? 0 : m_air.front().count * smooth(0.80, 1.0, m_air.front().t)));
    tR = m_t - d * (m_air.empty() ? m_landed : m_air.back().sheet + m_air.back().count * smooth(0.0, 0.20, m_air.back().t));
    tL = std::max(0.0, tL); tR = std::max(0.0, tR);

    const double f = sheets() ? turned / sheets() : 0, o = m_open;
    const double lean = 1 - 2 * f;
    const double open = qDegreesToRadians(66.0) * (lean < 0 ? -1 : 1) * std::pow(std::abs(lean), 1.25);
    const double a = mix(M_PI_2, open, o);                       // how upright the spine stands
    S = M_PI_2 - a;
    R = { (1 - f) * m_t * std::cos(a), Board + m_t * std::max(0.0, -std::sin(a)) };
    L = { -f * m_t * std::cos(a), Board + m_t * std::max(0.0, std::sin(a)) };
    const auto droop = [&](double y) { return std::asin(std::min(0.9, (y - Board) / (m_w + Over))); };
    B = o * (M_PI + droop(Board + m_t * std::max(0.0, std::sin(open))));
    K = -droop(R.y());
    // A round spine has to flatten when it lies on the desk
    m_round = std::min(1.0, (0.27 + 0.4 * m_t * std::abs(std::sin(a))) / ((0.16 + bulge()) * std::abs(std::cos(a)) + 1e-3));
    emit poseChanged();
}

QPointF BookModel::root(double p) const { return R + p * QPointF(-std::cos(M_PI_2 - S), std::sin(M_PI_2 - S)); }

double BookModel::spineLead(double p) const
{
    const double c = std::cos(M_PI * (std::clamp(p / m_t, 0.0, 1.0) - 0.5));
    return m_round * (bulge() - 0.10) * std::pow(std::max(0.0, c), 0.8);
}

BookModel::Rest BookModel::rest(bool right, double p, double depth) const
{
    Rest r;
    r.lead = spineLead(right ? p : m_t - p);
    r.sign = right ? 1 : -1;
    r.base = right ? K : B;
    r.phi = right ? S - K : B - S;
    r.reach = std::max(0.02, bendLength(r.phi) * p);
    // Paper is stiff: near the spine it springs up a little. Thick stacks squash that flat lower down.
    const double low = std::max(0.0, 1 - depth / 0.6), k = depth > 0 ? std::min(1.0, p / depth) : 1;
    r.bump = 0.20 * std::min(1.0, std::abs(r.phi) / 1.0) * m_open * (low + (1 - low) * k);
    return r;
}

double BookModel::angle(const Rest &r, double s) const
{
    s -= r.lead;
    if (s < 0) return S;
    const double u = s / r.reach, x = s / 2.1;
    const double rel = (u < 1 ? r.phi * (1 - u) * (1 - u) : 0) + std::atan(r.bump / 2.1 * (1 - x) * std::exp(1 - x));
    return r.base + r.sign * rel;
}

BookModel::Curve BookModel::trace(QPointF at, const std::function<double(double)> &angleAt, double length) const
{
    Curve c{ at };
    const auto &s = samples();
    c.reserve(s.size());
    for (size_t k = 1; k < s.size(); ++k) {
        const double from = s[k - 1] * length, step = (s[k] - s[k - 1]) * length;
        const int n = from < 5 ? 6 : 2;            // the tight bend is near the spine
        for (int h = 0; h < n; ++h) {
            const double a = angleAt(from + step * (h + 0.5) / n);
            at += QPointF(std::cos(a), std::sin(a)) * (step / n);
        }
        c.push_back(at);
    }
    return c;
}

BookModel::Curve BookModel::resting(bool right, double p, double length) const
{
    const double back = right ? p : m_t - p, depth = right ? tR : tL;
    const Rest r = rest(right, p, depth);
    const QPointF n(std::cos(S), std::sin(S));
    return trace(root(back) - n * r.lead, [&](double s) { return angle(r, s); }, length);
}

BookModel::Curve BookModel::lining(bool right) const
{
    const double a = right ? K : B, off = 0.02;
    const QPointF along(std::cos(a), std::sin(a)), up = (right ? 1 : -1) * QPointF(-along.y(), along.x());
    Curve c;
    for (double s : samples()) c.push_back((right ? R : L) + up * off + along * (s * (m_w + 0.08)));
    return c;
}

BookModel::Curve BookModel::flying(const Flight &f, double z01) const
{
    const double d = sheetDepth(), above = 0.008;
    const double pr = m_t - f.sheet * d, pl = f.end() * d;
    const Rest right = rest(true, pr + above, pr), left = rest(false, pl + above, pl);
    const double back = mix(pr + above, m_t - pl - above, f.t);
    // The outer edge leads and the near corner leads a touch more, as if a hand had picked it up there
    constexpr double edge = 0.34, corner = 0.07;
    const double t = f.t * (1 + edge + corner);
    const QPointF n(std::cos(S), std::sin(S));
    return trace(root(back) - n * mix(right.lead, left.lead, f.t), [&](double s) {
        const double q = s / m_w;
        const double e = smoother(t - edge * (1 - q) - corner * (1 - z01) * q);
        // its own weight pulls the middle down while the edge is carried over, but only as far as it has lifted
        const double sag = 0.34 * std::sin(M_PI * e) * std::sin(2 * M_PI * q) * std::cos(M_PI * f.t);
        return mix(angle(right, s), angle(left, s), e) - sag;
    }, m_w);
}

QList<QVector3D> BookModel::clothOutline() const
{
    // Drawn for the closed book, then every point turns with whatever it is glued to: a board, the spine, or
    // something in between across the hinge
    const double T = m_t + 2 * Board, c = 0.10, b = bulge(), groove = 0.16;
    QList<QPointF> out;
    const QList<QPointF> half{ { 1.5, 0.03 }, { 1.0, 0.03 }, { 0.62, 0.03 }, { 0.50, 0.05 }, { 0.40, groove }, { 0.28, groove + 0.02 }, { 0.17, 0.06 }, { 0.05, 0.02 }, { -0.08, 0.03 } };
    out << half;
    constexpr int n = 18;
    for (int k = 0; k <= n; ++k) {
        const double a = -M_PI_2 + M_PI * k / n;
        out << QPointF(-0.16 - b * std::pow(std::max(0.0, std::cos(a)), 0.8), T / 2 + (T / 2 - 0.05) * std::sin(a));
    }
    for (int k = half.size() - 1; k >= 0; --k) out << QPointF(half[k].x(), T - half[k].y());
    const int inside = out.size();               // from here on, the lining: it must stay under the first leaf
    out << QPointF(1.5, T - 0.2) << QPointF(0.62, T - 0.2) << QPointF(0.40, T - 0.29) << QPointF(0.17, T - 0.27) << QPointF(0.04, T - 0.25) << QPointF(-0.08, T - 0.2);
    for (int k = n; k >= 0; --k) {
        const double a = -M_PI_2 + M_PI * k / n;
        out << QPointF(-0.10 - (b - c) * std::pow(std::max(0.0, std::cos(a)), 0.8), T / 2 + (T / 2 - 0.2) * std::sin(a));
    }
    out << QPointF(-0.08, 0.2) << QPointF(0.04, 0.25) << QPointF(0.17, 0.27) << QPointF(0.40, 0.29) << QPointF(0.62, 0.2) << QPointF(1.5, 0.2);
    QList<QVector3D> pts;
    for (int k = 0; k < out.size(); ++k) {
        const QPointF q = out[k];
        const bool top = q.y() > T / 2;
        const double bend = std::clamp((top ? B - S : S - K) / M_PI, 0.0, 1.0);
        const double w = k < inside ? smooth(0.05 - 0.10 * bend, 0.62 - 0.35 * bend, q.x()) : smooth(-0.02, 0.04, q.x()), angle = mix(S, top ? B : K, w);
        QPointF rel(q.x() < 0 ? q.x() * m_round : q.x(), q.y() - Board - (top ? m_t : 0));
        // cloth pulls tight over the joint as it opens, or it would bulge up between the pages
        const double outward = top ? rel.y() : -rel.y();
        if (outward > 0) rel.setY(rel.y() * (1 - 0.97 * smooth(0.0, 0.6, bend) * (1 - smooth(0.12, 0.45, q.x()))));
        rel = (top ? L : R) + rotated(rel, angle);
        pts << QVector3D(rel.x(), rel.y(), 0);
    }
    return pts;
}

// ---- drawing ----

void BookMesh::setBook(BookModel *b)
{
    if (b == m_book) return;
    if (m_book) m_book->disconnect(this);
    m_book = b;
    if (b) {
        connect(b, &BookModel::poseChanged, this, &BookMesh::refresh);
        connect(b, &BookModel::sizeChanged, this, &BookMesh::refresh);
    }
    emit changed();
}

void BookMesh::refresh()
{
    if (m_part == AirFront || m_part == AirBack) {
        const auto *f = m_book->inSlot(m_slot);
        const int now = f ? f->sheet : -1, count = f ? f->count : 1;
        const bool idle = now < 0 && m_sheet < 0;
        if (now != m_sheet || count != m_count) { m_sheet = now; m_count = count; emit sheetChanged(); }
        if (idle) return;
    }
    rebuild();
}

namespace {
QVector3D at(QPointF p, double z) { return { float(p.x()), float(p.y()), float(z) }; }

void quadFacing(Mesh &m, quint32 a, quint32 b, quint32 c, quint32 d)
{
    const auto g = QVector3D::crossProduct(m.v[c].p - m.v[a].p, m.v[d].p - m.v[b].p);
    if (QVector3D::dotProduct(g, m.v[a].n + m.v[b].n + m.v[c].n + m.v[d].n) >= 0) m.quad(a, b, c, d);
    else m.quad(a, d, c, b);
}

// One side of a leaf. Rows run from the far edge to the near edge. front: the side that faces up on the right.
Mesh leaf(const std::vector<BookModel::Curve> &rows, double depth, bool front)
{
    Mesh m;
    const auto &s = BookModel::samples();
    const int nu = s.size(), nv = rows.size();
    auto P = [&](int j, int k) { return at(rows[j][k], depth * (double(j) / (nv - 1) - 0.5)); };
    for (int j = 0; j < nv; ++j)
        for (int k = 0; k < nu; ++k) {
            const auto du = P(j, std::min(k + 1, nu - 1)) - P(j, std::max(k - 1, 0));
            const auto dv = P(std::min(j + 1, nv - 1), k) - P(std::max(j - 1, 0), k);
            auto n = QVector3D::crossProduct(dv, du).normalized();
            if (!front) n = -n;
            m.v << Vtx{ P(j, k), n, {}, {}, { float(front ? s[k] : 1 - s[k]), float(j) / (nv - 1) } };
        }
    for (int j = 0; j + 1 < nv; ++j)
        for (int k = 0; k + 1 < nu; ++k) { const quint32 q = j * nu + k; quadFacing(m, q, q + 1, q + nu + 1, q + nu); }
    return m;
}

// The cut edges of a pile of leaves: near, far and outer sides
Mesh pile(const BookModel &b, bool right)
{
    Mesh m;
    const double depth = right ? b.rightDepth() : b.leftDepth(), h = b.height() / 2, tex = 1.55;
    if (depth < 1e-4) return m;
    constexpr int layers = 12;
    std::vector<BookModel::Curve> c;
    for (int l = 0; l <= layers; ++l) c.push_back(b.resting(right, depth * l / layers, b.width()));
    const auto &s = BookModel::samples();
    const int nu = s.size();
    for (int side : { 1, -1 }) {
        const quint32 base = m.v.size();
        for (int l = 0; l <= layers; ++l)
            for (int k = 0; k < nu; ++k)
                m.v << Vtx{ at(c[l][k], side * h), { 0, 0, float(side) }, {}, {}, { float(s[k] * b.width() / tex), float(depth * l / layers / tex) } };
        for (int l = 0; l < layers; ++l)
            for (int k = 0; k + 1 < nu; ++k) { const quint32 q = base + l * nu + k; quadFacing(m, q, q + 1, q + nu + 1, q + nu); }
    }
    const quint32 base = m.v.size();
    for (int l = 0; l <= layers; ++l) {
        const QPointF d = c[std::min(l + 1, layers)].back() - c[std::max(l - 1, 0)].back();
        QVector3D n = QVector3D(d.y(), -d.x(), 0).normalized();
        const QPointF out = c[l].back() - c[l][nu - 4];
        if (QVector3D::dotProduct(n, QVector3D(out.x(), out.y(), 0)) < 0) n = -n;
        for (int side : { 1, -1 }) m.v << Vtx{ at(c[l].back(), side * h), n, {}, {}, { float(side * h / tex), float(depth * l / layers / tex) } };
    }
    for (int l = 0; l < layers; ++l) { const quint32 q = base + 2 * l; quadFacing(m, q, q + 1, q + 3, q + 2); }
    return m;
}
}

Mesh BookMesh::build() const
{
    if (!m_book) return {};
    const BookModel &b = *m_book;
    const auto flat = [&](bool right, double p, double length, double depth, bool front) {
        const auto c = b.resting(right, p, length);
        return leaf({ c, c }, depth, front);
    };
    switch (m_part) {
    case LeftPage: return flat(false, b.leftDepth(), b.width(), b.height(), false);
    case RightPage: return flat(true, b.rightDepth(), b.width(), b.height(), true);
    case LeftStack: return pile(b, false);
    case RightStack: return pile(b, true);
    // pasted down, so it follows the board exactly
    case FrontPaper: return leaf({ b.lining(false), b.lining(false) }, b.height() + 0.2, false);
    case BackPaper: return leaf({ b.lining(true), b.lining(true) }, b.height() + 0.2, true);
    case Cloth: return extruded(b.clothOutline(), b.height() + 2 * BookModel::Over, 50, 27);
    case AirFront:
    case AirBack: {
        const auto *f = b.inSlot(m_slot);
        if (!f) return {};
        std::vector<BookModel::Curve> rows;
        constexpr int n = 12;
        for (int j = 0; j <= n; ++j) rows.push_back(b.flying(*f, double(j) / n));
        return leaf(rows, b.height(), m_part == AirFront);
    }
    }
    return {};
}
