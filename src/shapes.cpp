#include "shapes.h"
#include <QRandomGenerator>
#include <QtMath>
#include <cmath>
#include <cstring>

namespace {
QVector3D v3(const QVariant &v)
{
    const auto l = v.toList();
    return { l.value(0).toFloat(), l.value(1).toFloat(), l.value(2).toFloat() };
}
QVector3D catmull(const QVector3D &a, const QVector3D &b, const QVector3D &c, const QVector3D &d, float t)
{
    const float t2 = t * t, t3 = t2 * t;
    return 0.5f * ((2 * b) + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t2 + (3 * b - a - 3 * c + d) * t3);
}
QList<QVector3D> smoothPath(const QList<QVector3D> &p, int steps)
{
    if (p.size() < 3) return p;
    QList<QVector3D> out;
    for (int k = 0; k + 1 < p.size(); ++k) {
        const auto a = k ? p[k - 1] : 2 * p[0] - p[1];
        const auto d = k + 2 < p.size() ? p[k + 2] : 2 * p.last() - p[p.size() - 2];
        for (int s = 0; s < steps; ++s) out << catmull(a, p[k], p[k + 1], d, float(s) / steps);
    }
    return out << p.last();
}
float smoothstep(float a, float b, float x)
{
    x = qBound(0.f, (x - a) / (b - a), 1.f);
    return x * x * (3 - 2 * x);
}
}

void Mesh::surface(int nu, int nv, const std::function<QVector3D(float, float)> &f,
                   const std::function<QVector2D(float, float)> &uv, bool flip)
{
    const quint32 base = v.size();
    const float e = 1e-3f;
    for (int j = 0; j <= nv; ++j)
        for (int k = 0; k <= nu; ++k) {
            const float a = float(k) / nu, b = float(j) / nv;
            const auto du = f(qMin(a + e, 1.f), b) - f(qMax(a - e, 0.f), b);
            const auto dv = f(a, qMin(b + e, 1.f)) - f(a, qMax(b - e, 0.f));
            auto n = QVector3D::crossProduct(du, dv).normalized();
            if (flip) n = -n;
            v << Vtx{ f(a, b), n, {}, {}, uv ? uv(a, b) : QVector2D(a, b) };
        }
    for (int j = 0; j < nv; ++j)
        for (int k = 0; k < nu; ++k) {
            const quint32 q = base + j * (nu + 1) + k, r = q + nu + 1;
            if (flip) quad(q, r, r + 1, q + 1);
            else quad(q, q + 1, r + 1, r);
        }
}

void Mesh::boxMapUv(float s)
{
    // per triangle, so split vertices first
    QList<Vtx> nv;
    nv.reserve(i.size());
    for (int k = 0; k + 2 < i.size(); k += 3) {
        const auto fn = v[i[k]].n + v[i[k + 1]].n + v[i[k + 2]].n;
        const float ax = qAbs(fn.x()), ay = qAbs(fn.y()), az = qAbs(fn.z());
        for (int c = 0; c < 3; ++c) {
            Vtx x = v[i[k + c]];
            if (ay >= ax && ay >= az) x.uv = { x.p.x() / s, -x.p.z() / s };
            else if (az >= ax) x.uv = { x.p.x() / s, x.p.y() / s };
            else x.uv = { x.p.z() / s, x.p.y() / s };
            nv << x;
        }
    }
    v = nv;
    for (int k = 0; k < i.size(); ++k) i[k] = k;
}

void Mesh::tangents()
{
    for (int k = 0; k + 2 < i.size(); k += 3) {
        Vtx &a = v[i[k]], &b = v[i[k + 1]], &c = v[i[k + 2]];
        const auto e1 = b.p - a.p, e2 = c.p - a.p;
        const auto d1 = b.uv - a.uv, d2 = c.uv - a.uv;
        const float det = d1.x() * d2.y() - d2.x() * d1.y();
        if (qAbs(det) < 1e-12f) continue;
        const auto t = ((e1 * d2.y() - e2 * d1.y()) / det).normalized();
        const auto bi = ((e2 * d1.x() - e1 * d2.x()) / det).normalized();
        for (Vtx *x : { &a, &b, &c }) { x->t += t; x->b += bi; }
    }
    for (Vtx &x : v) {
        x.t = (x.t - x.n * QVector3D::dotProduct(x.n, x.t)).normalized();
        if (x.t.isNull())
            x.t = QVector3D::crossProduct(qAbs(x.n.y()) < 0.9f ? QVector3D(0, 1, 0) : QVector3D(1, 0, 0), x.n).normalized();
        const auto bi = QVector3D::crossProduct(x.n, x.t);
        x.b = QVector3D::dotProduct(bi, x.b) < 0 ? -bi : bi;
    }
}

void Shape::rebuild()
{
    if (!ready) return;
    Mesh m = build();
    m.tangents();
    clear();
    constexpr int stride = 14 * sizeof(float);
    QByteArray vd(m.v.size() * stride, Qt::Uninitialized);
    auto *o = reinterpret_cast<float *>(vd.data());
    QVector3D lo(1e9, 1e9, 1e9), hi(-1e9, -1e9, -1e9);
    for (const Vtx &x : std::as_const(m.v)) {
        for (const auto &q : { x.p, x.n, x.t, x.b }) { *o++ = q.x(); *o++ = q.y(); *o++ = q.z(); }
        *o++ = x.uv.x(); *o++ = x.uv.y();
        for (int c = 0; c < 3; ++c) { lo[c] = qMin(lo[c], x.p[c]); hi[c] = qMax(hi[c], x.p[c]); }
    }
    setStride(stride);
    setVertexData(vd);
    setIndexData(QByteArray(reinterpret_cast<const char *>(m.i.constData()), m.i.size() * sizeof(quint32)));
    setPrimitiveType(PrimitiveType::Triangles);
    addAttribute(Attribute::PositionSemantic, 0, Attribute::F32Type);
    addAttribute(Attribute::NormalSemantic, 12, Attribute::F32Type);
    addAttribute(Attribute::TangentSemantic, 24, Attribute::F32Type);
    addAttribute(Attribute::BinormalSemantic, 36, Attribute::F32Type);
    addAttribute(Attribute::TexCoordSemantic, 48, Attribute::F32Type);
    addAttribute(Attribute::IndexSemantic, 0, Attribute::U32Type);
    if (!m.v.isEmpty()) setBounds(lo, hi);
    update();
}

Mesh RoundedBox::build() const
{
    // a cube-sphere pushed apart into a box
    Mesh m;
    const QVector3D h = size / 2;
    const float r = qMin(radius, qMin(h.x(), qMin(h.y(), h.z())));
    const QVector3D core = h - QVector3D(r, r, r);
    const int n = qMax(1, segments);
    QList<QPair<float, float>> steps;            // (direction, which side of the core)
    for (int k = 0; k <= n; ++k) steps << qMakePair(-1.f + float(k) / n, -1.f);
    for (int k = 0; k <= n; ++k) steps << qMakePair(float(k) / n, 1.f);
    const int c = steps.size();
    for (int axis = 0; axis < 3; ++axis)
        for (int side = -1; side <= 1; side += 2) {
            const int u = (axis + 1) % 3, w = (axis + 2) % 3;
            const quint32 base = m.v.size();
            for (int j = 0; j < c; ++j)
                for (int k = 0; k < c; ++k) {
                    QVector3D d;
                    d[axis] = side;
                    d[u] = std::tan(steps[k].first * float(M_PI_4));
                    d[w] = std::tan(steps[j].first * float(M_PI_4));
                    d.normalize();
                    QVector3D q;
                    q[axis] = side * core[axis];
                    q[u] = steps[k].second * core[u];
                    q[w] = steps[j].second * core[w];
                    m.v << Vtx{ q + d * r, d, {}, {}, {} };
                }
            for (int j = 0; j + 1 < c; ++j)
                for (int k = 0; k + 1 < c; ++k) {
                    const quint32 a = base + j * c + k, b = a + c;
                    if (side > 0) m.quad(a, a + 1, b + 1, b);
                    else m.quad(a, b, b + 1, a + 1);
                }
        }
    m.boxMapUv(texSize);
    return m;
}

Mesh Lathe::build() const
{
    Mesh m;
    QList<QVector3D> p;
    for (const auto &q : profile) p << v3(q);
    if (smooth) p = smoothPath(p, 8);
    if (p.size() < 2) return m;
    float len = 0;
    QList<float> at{ 0 };
    for (int k = 1; k < p.size(); ++k) at << (len += (p[k] - p[k - 1]).length());
    auto segN = [&](int k) { const auto d = (p[k + 1] - p[k]).normalized(); return QVector3D(d.y(), -d.x(), 0); };
    const float cosc = std::cos(qDegreesToRadians(crease));
    for (int k = 0; k + 1 < p.size(); ++k) {
        QVector3D n0 = segN(k), n1 = n0;
        if (k > 0 && QVector3D::dotProduct(segN(k - 1), n0) > cosc) n0 = (n0 + segN(k - 1)).normalized();
        if (k + 2 < p.size() && QVector3D::dotProduct(segN(k + 1), n1) > cosc) n1 = (n1 + segN(k + 1)).normalized();
        const quint32 base = m.v.size();
        for (int s = 0; s <= segments; ++s) {
            const float a = 2 * M_PI * s / segments, ca = std::cos(a), sa = std::sin(a);
            m.v << Vtx{ { p[k].x() * ca, p[k].y(), p[k].x() * sa }, { n0.x() * ca, n0.y(), n0.x() * sa }, {}, {}, { float(s) / segments, at[k] / len } };
            m.v << Vtx{ { p[k + 1].x() * ca, p[k + 1].y(), p[k + 1].x() * sa }, { n1.x() * ca, n1.y(), n1.x() * sa }, {}, {}, { float(s) / segments, at[k + 1] / len } };
        }
        for (int s = 0; s < segments; ++s) { const quint32 a = base + 2 * s; m.quad(a, a + 1, a + 3, a + 2); }
    }
    return m;
}

Mesh Tube::build() const
{
    Mesh m;
    QList<QVector3D> p;
    for (const auto &q : path) p << v3(q);
    if (smooth) p = smoothPath(p, steps);
    if (p.size() < 2) return m;
    const float r2 = radius2 > 0 ? radius2 : radius;
    QVector3D x = QVector3D::crossProduct(up, p[1] - p[0]).normalized();
    if (x.isNull()) x = QVector3D::crossProduct(QVector3D(1, 0, 0.01f), p[1] - p[0]).normalized();
    float along = 0;
    for (int k = 0; k < p.size(); ++k) {
        const auto d = (p[qMin(k + 1, int(p.size()) - 1)] - p[qMax(k - 1, 0)]).normalized();
        x = (x - d * QVector3D::dotProduct(x, d)).normalized();      // carry the frame along, no twisting
        const auto y = QVector3D::crossProduct(d, x);
        if (k) along += (p[k] - p[k - 1]).length();
        const float s = 1 + (taper - 1) * k / (p.size() - 1);
        for (int j = 0; j <= sides; ++j) {
            const float a = 2 * M_PI * j / sides, ca = std::cos(a), sa = std::sin(a);
            m.v << Vtx{ p[k] + (x * ca * radius + y * sa * r2) * s, (x * ca * r2 + y * sa * radius).normalized(), {}, {},
                        { float(j) / sides, along / (6.2832f * radius) } };
        }
    }
    const int c = sides + 1;
    for (int k = 0; k + 1 < p.size(); ++k)
        for (int j = 0; j < sides; ++j) { const quint32 a = k * c + j; m.quad(a, a + 1, a + c + 1, a + c); }
    for (int end = 0; end < 2; ++end) {                              // caps
        const int k = end ? p.size() - 1 : 0;
        const auto n = (end ? p[k] - p[k - 1] : p[0] - p[1]).normalized();
        const quint32 base = m.v.size();
        m.v << Vtx{ p[k], n, {}, {}, {} };
        for (int j = 0; j <= sides; ++j) { Vtx q = m.v[k * c + j]; q.n = n; m.v << q; }
        for (int j = 0; j < sides; ++j) end ? m.tri(base, base + 1 + j, base + 2 + j) : m.tri(base, base + 2 + j, base + 1 + j);
    }
    return m;
}

Mesh Extrude::build() const
{
    QList<QVector3D> p;
    for (const auto &q : outline) { auto x = v3(q); x.setZ(0); p << x; }
    return extruded(p, depth, crease, texSize);
}

Mesh extruded(QList<QVector3D> p, float depth, float crease, float texSize)
{
    Mesh m;
    const int n = p.size();
    if (n < 3) return m;
    float area = 0;
    for (int k = 0; k < n; ++k) area += p[k].x() * p[(k + 1) % n].y() - p[(k + 1) % n].x() * p[k].y();
    if (area < 0) std::reverse(p.begin(), p.end());
    auto en = [&](int k) { const auto d = (p[(k + 1) % n] - p[(k + n) % n]).normalized(); return QVector3D(d.y(), -d.x(), 0); };
    const float cosc = std::cos(qDegreesToRadians(crease)), h = depth / 2;
    for (int k = 0; k < n; ++k) {
        QVector3D n0 = en(k), n1 = n0;
        const auto prev = en((k + n - 1) % n), next = en((k + 1) % n);
        if (QVector3D::dotProduct(prev, n0) > cosc) n0 = (n0 + prev).normalized();
        if (QVector3D::dotProduct(next, n1) > cosc) n1 = (n1 + next).normalized();
        const auto a = p[k], b = p[(k + 1) % n], z = QVector3D(0, 0, h);
        const quint32 q = m.v.size();
        m.v << Vtx{ a + z, n0, {}, {}, {} } << Vtx{ a - z, n0, {}, {}, {} } << Vtx{ b - z, n1, {}, {}, {} } << Vtx{ b + z, n1, {}, {}, {} };
        m.quad(q, q + 1, q + 2, q + 3);
    }
    // caps by ear clipping
    QList<int> idx;
    for (int k = 0; k < n; ++k) idx << k;
    auto cr = [&](int a, int b, int c) { const auto u = p[b] - p[a], w = p[c] - p[a]; return u.x() * w.y() - u.y() * w.x(); };
    const quint32 front = m.v.size();
    for (const auto &q : p) m.v << Vtx{ q + QVector3D(0, 0, h), { 0, 0, 1 }, {}, {}, {} };
    const quint32 back = m.v.size();
    for (const auto &q : p) m.v << Vtx{ q - QVector3D(0, 0, h), { 0, 0, -1 }, {}, {}, {} };
    while (idx.size() >= 3) {
        bool cut = false;
        for (int k = 0; k < idx.size() && !cut; ++k) {
            const int a = idx[(k + idx.size() - 1) % idx.size()], b = idx[k], c = idx[(k + 1) % idx.size()];
            if (cr(a, b, c) <= 1e-7f && idx.size() > 3) continue;
            bool inside = false;
            for (int q : std::as_const(idx))
                if (q != a && q != b && q != c && cr(a, b, q) >= 0 && cr(b, c, q) >= 0 && cr(c, a, q) >= 0) { inside = true; break; }
            if (inside) continue;
            m.tri(front + a, front + b, front + c);
            m.tri(back + a, back + c, back + b);
            idx.removeAt(k);
            cut = true;
        }
        if (!cut) break;
    }
    m.boxMapUv(texSize);
    return m;
}

Mesh Sheet::build() const
{
    Mesh m;
    const float w = size.x() / 2, h = size.y() / 2;
    const QVector3D n(0, 1, 0);
    m.v << Vtx{ { -w, 0, h }, n, {}, {}, { 0, 0 } } << Vtx{ { w, 0, h }, n, {}, {}, { 1, 0 } }
        << Vtx{ { w, 0, -h }, n, {}, {}, { 1, 1 } } << Vtx{ { -w, 0, -h }, n, {}, {}, { 0, 1 } };
    m.quad(0, 1, 2, 3);
    return m;
}

Mesh Rose::build() const
{
    Mesh m;
    QRandomGenerator rng(seed);
    auto rnd = [&] { return float(rng.generateDouble()); };
    // One petal: u across, v from base to lip. Both faces are built so either side is lit properly.
    auto petal = [&](const std::function<QVector3D(float, float)> &f) {
        m.surface(18, 18, f);
        const int from = m.v.size();
        m.surface(18, 18, f, {}, true);
        for (int k = from; k < m.v.size(); ++k) m.v[k].p += m.v[k].n * 0.03f;
    };
    auto halfWidth = [](float v) {       // petal silhouette
        return std::pow(std::sin(float(M_PI) * (0.10f + 0.80f * std::pow(v, 0.75f))), 0.55f) * (0.35f + 0.65f * smoothstep(0, 0.5f, v));
    };
    if (single) {
        const float w = 0.72f * radius, l = 1.1f * radius, ph = rnd() * 6.28f;
        petal([=, this](float u, float v) {
            const float s = (u - 0.5f) * 2, hw = halfWidth(v) * w;
            const float cup = 0.17f * radius * s * s * (0.5f + 0.5f * v) + 0.20f * radius * smoothstep(0.45f, 1.0f, v)
                            + 0.16f * radius * smoothstep(0.5f, 0.0f, v)
                            + 0.035f * radius * std::sin(4 * s + ph) * v;
            return QVector3D(s * hw, 0.05f + cup, (v - 0.5f) * l * (1 - 0.10f * s * s));
        });
        return m;
    }
    const float golden = 2.39996f;
    for (int k = 0; k < petals; ++k) {
        const float t = float(k) / (petals - 1);                     // 0 = heart, 1 = outermost
        const float ang = k * golden + (rnd() - 0.5f) * 0.35f;
        const float ph = rnd() * 6.28f, wob = 0.02f + 0.05f * t;
        const float rad = radius * (0.10f + 0.62f * std::pow(t, 0.85f));      // how far out it stands
        const float height = radius * (1.42f - 0.40f * t + 0.10f * rnd());
        const float wrap = 2.7f - 1.45f * t;                          // half-angle: inner petals wrap right round
        const float open = 0.62f * std::pow(t, 1.5f);                 // outward lean
        const float curl = 0.42f * smoothstep(0.25f, 1.0f, t);        // lip rolls back
        petal([=, this](float u, float v) {
            const float s = (u - 0.5f) * 2, hw = halfWidth(v);
            const float a = ang + s * hw * wrap * (t < 0.3f ? 1.f : 0.86f);
            const float bulge = std::sin(float(M_PI) * qMin(1.f, 0.15f + v * 0.75f));
            float r = rad * (0.22f + 0.78f * bulge) + open * radius * v * v * 0.75f
                    + (t < 0.3f ? s * 0.09f * radius : 0.05f * radius * s * s);
            const float lip = smoothstep(0.72f, 1.0f, v);
            r += curl * radius * 0.42f * lip + wob * radius * std::sin(4 * s + ph) * v * v;
            const float y = height * v * (1 - 0.18f * s * s * v) - curl * radius * 0.26f * lip * lip - open * radius * 0.55f * v * v;
            return QVector3D(r * std::cos(a), y, r * std::sin(a));
        });
    }
    return m;
}

Mesh Leaf::build() const
{
    Mesh m;
    auto f = [this](float u, float v) {
        const float s = (u - 0.5f) * 2;
        const float hw = 0.5f * width * std::pow(std::sin(float(M_PI) * std::pow(v, 0.8f)), 0.8f)
                       * (1 + 0.05f * std::sin(v * 60));                       // toothed edge
        return QVector3D(s * hw, 0.28f * width * qAbs(s) * std::sin(float(M_PI) * v) - droop * v * v + 0.4f * droop * v, v * length);
    };
    m.surface(12, 48, f);
    const int from = m.v.size();
    m.surface(12, 48, f, {}, true);
    for (int k = from; k < m.v.size(); ++k) m.v[k].p += m.v[k].n * 0.03f;
    return m;
}

Mesh Stitches::build() const
{
    Mesh m;
    const float hx = size.x() / 2 - corner, hz = size.y() / 2 - corner, arc = corner * float(M_PI_2);
    const float total = 4 * hx + 4 * hz + 4 * arc;
    auto at = [&](float d) {                       // point at distance d around the outline
        const QVector2D c[4] = { { hx, -hz }, { hx, hz }, { -hx, hz }, { -hx, -hz } };
        const float straight[4] = { 2 * hx, 2 * hz, 2 * hx, 2 * hz };
        for (int k = 0; k < 4; ++k) {
            const float a = k * float(M_PI_2);
            const QVector2D dir(std::cos(a), std::sin(a)), out(std::sin(a), -std::cos(a));
            if (d < straight[k]) { const auto q = c[k] + out * corner - dir * (straight[k] - d); return QVector3D(q.x(), 0, q.y()); }
            d -= straight[k];
            if (d < arc) { const float t = d / corner; const auto q = c[k] + (out * std::cos(t) + dir * std::sin(t)) * corner; return QVector3D(q.x(), 0, q.y()); }
            d -= arc;
        }
        return QVector3D(-hx, 0, -hz - corner);
    };
    const int n = qRound(total / pitch);
    for (int k = 0; k < n; ++k) {
        const auto a = at(total * (k + 0.16f) / n), b = at(total * (k + 0.84f) / n);
        const auto d = (b - a).normalized(), side = QVector3D::crossProduct(QVector3D(0, 1, 0), d);
        m.surface(6, 5, [=, this](float u, float v) {      // half-buried thread, pulled down at both ends
            const float ang = u * float(M_PI), pull = std::pow(std::sin(float(M_PI) * v), 0.45f);
            return a + (b - a) * v + side * std::cos(ang) * -thread * (0.55f + 0.45f * pull)
                 + QVector3D(0, 1, 0) * (std::sin(ang) * thread * 1.2f * pull - 0.01f);
        }, {}, true);
    }
    return m;
}
