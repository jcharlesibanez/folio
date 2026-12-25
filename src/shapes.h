// Parametric meshes used to model the desk and everything on it. Units are centimetres.
#pragma once
#include <QQuick3DGeometry>
#include <QVariantList>
#include <QVector2D>
#include <QVector3D>
#include <functional>

struct Vtx { QVector3D p, n, t, b; QVector2D uv; };

struct Mesh {
    QList<Vtx> v;
    QList<quint32> i;
    void tri(quint32 a, quint32 b, quint32 c) { i << a << b << c; }
    void quad(quint32 a, quint32 b, quint32 c, quint32 d) { tri(a, b, c); tri(a, c, d); }
    // grid of (nu+1)x(nv+1) points; normals come from the surface itself
    void surface(int nu, int nv, const std::function<QVector3D(float, float)> &f,
                 const std::function<QVector2D(float, float)> &uv = {}, bool flip = false);
    void boxMapUv(float cmPerRepeat);   // planar UVs from the dominant normal axis
    void tangents();
};

// Closed outline in x/y drawn along z, centred
Mesh extruded(QList<QVector3D> outline, float depth, float crease, float texSize);

class Shape : public QQuick3DGeometry
{
    Q_OBJECT
    QML_ANONYMOUS
public:
    explicit Shape(QQuick3DObject *parent = nullptr) : QQuick3DGeometry(parent) {}
protected:
    virtual Mesh build() const = 0;
    void componentComplete() override { QQuick3DGeometry::componentComplete(); ready = true; rebuild(); }
public slots:
    void rebuild();
private:
    bool ready = false;
};

#define SHAPE_PROP(type, name, def) \
    Q_PROPERTY(type name MEMBER name NOTIFY changed) \
public: type name = def;

class RoundedBox : public Shape
{
    Q_OBJECT
    QML_ELEMENT
    SHAPE_PROP(QVector3D, size, QVector3D(10, 10, 10))
    SHAPE_PROP(float, radius, 0.5f)
    SHAPE_PROP(int, segments, 5)
    SHAPE_PROP(float, texSize, 100)     // cm covered by one texture repeat
public:
    RoundedBox() { connect(this, &RoundedBox::changed, this, &Shape::rebuild); }
signals: void changed();
protected: Mesh build() const override;
};

// Profile [[radius, y], ...] spun around Y. smooth: Catmull-Rom through the points.
class Lathe : public Shape
{
    Q_OBJECT
    QML_ELEMENT
    SHAPE_PROP(QVariantList, profile, {})
    SHAPE_PROP(int, segments, 72)
    SHAPE_PROP(bool, smooth, false)
    SHAPE_PROP(float, crease, 32)       // degrees; sharper corners stay hard
public:
    Lathe() { connect(this, &Lathe::changed, this, &Shape::rebuild); }
signals: void changed();
protected: Mesh build() const override;
};

// Tube or flat ribbon along a smooth path [[x, y, z], ...]
class Tube : public Shape
{
    Q_OBJECT
    QML_ELEMENT
    SHAPE_PROP(QVariantList, path, {})
    SHAPE_PROP(float, radius, 0.5f)
    SHAPE_PROP(float, radius2, 0)       // second axis; 0 = round
    SHAPE_PROP(float, taper, 1)         // radius multiplier at the end
    SHAPE_PROP(int, sides, 20)
    SHAPE_PROP(int, steps, 12)          // per path segment
    SHAPE_PROP(bool, smooth, true)
    SHAPE_PROP(QVector3D, up, QVector3D(0, 1, 0))
public:
    Tube() { connect(this, &Tube::changed, this, &Shape::rebuild); }
signals: void changed();
protected: Mesh build() const override;
};

// Closed outline [[x, y], ...] (counter-clockwise) extruded along Z, centred
class Extrude : public Shape
{
    Q_OBJECT
    QML_ELEMENT
    SHAPE_PROP(QVariantList, outline, {})
    SHAPE_PROP(float, depth, 10)
    SHAPE_PROP(float, crease, 32)
    SHAPE_PROP(float, texSize, 100)
public:
    Extrude() { connect(this, &Extrude::changed, this, &Shape::rebuild); }
signals: void changed();
protected: Mesh build() const override;
};

// Flat sheet in the XZ plane facing up, uv (0,0)-(1,1), v up = -Z
class Sheet : public Shape
{
    Q_OBJECT
    QML_ELEMENT
    SHAPE_PROP(QVector2D, size, QVector2D(10, 10))
public:
    Sheet() { connect(this, &Sheet::changed, this, &Shape::rebuild); }
signals: void changed();
protected: Mesh build() const override;
};

// Rose head: spiralled, cupped petals. single = one loose petal lying down.
class Rose : public Shape
{
    Q_OBJECT
    QML_ELEMENT
    SHAPE_PROP(int, petals, 26)
    SHAPE_PROP(float, radius, 3.4f)
    SHAPE_PROP(int, seed, 7)
    SHAPE_PROP(bool, single, false)
public:
    Rose() { connect(this, &Rose::changed, this, &Shape::rebuild); }
signals: void changed();
protected: Mesh build() const override;
};

class Leaf : public Shape
{
    Q_OBJECT
    QML_ELEMENT
    SHAPE_PROP(float, length, 5)
    SHAPE_PROP(float, width, 2.6f)
    SHAPE_PROP(float, droop, 1.2f)
public:
    Leaf() { connect(this, &Leaf::changed, this, &Shape::rebuild); }
signals: void changed();
protected: Mesh build() const override;
};

// A run of thread stitches around a rounded rectangle lying in XZ
class Stitches : public Shape
{
    Q_OBJECT
    QML_ELEMENT
    SHAPE_PROP(QVector2D, size, QVector2D(40, 20))
    SHAPE_PROP(float, corner, 2)
    SHAPE_PROP(float, pitch, 0.7f)
    SHAPE_PROP(float, thread, 0.055f)
public:
    Stitches() { connect(this, &Stitches::changed, this, &Shape::rebuild); }
signals: void changed();
protected: Mesh build() const override;
};
