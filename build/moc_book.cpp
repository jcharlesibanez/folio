/****************************************************************************
** Meta object code from reading C++ file 'book.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../src/book.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'book.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN9BookModelE_t {};
} // unnamed namespace

template <> constexpr inline auto BookModel::qt_create_metaobjectdata<qt_meta_tag_ZN9BookModelE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "BookModel",
        "QML.Element",
        "auto",
        "sizeChanged",
        "",
        "poseChanged",
        "sheetsChanged",
        "goalChanged",
        "advance",
        "dt",
        "jump",
        "sheet",
        "hold",
        "t",
        "grab",
        "dir",
        "drag",
        "x",
        "pull",
        "corner",
        "QPointF",
        "letGo",
        "speed",
        "pagesAhead",
        "QVariantList",
        "ready",
        "width",
        "height",
        "block",
        "pages",
        "sheets",
        "open",
        "foreground",
        "landed",
        "resting",
        "goal",
        "moving",
        "frontPos",
        "QVector3D",
        "backPos",
        "frontAngle",
        "backAngle",
        "spineAngle",
        "spineRound",
        "frozen",
        "grabbed"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'sizeChanged'
        QtMocHelpers::SignalData<void()>(3, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'poseChanged'
        QtMocHelpers::SignalData<void()>(5, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'sheetsChanged'
        QtMocHelpers::SignalData<void()>(6, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'goalChanged'
        QtMocHelpers::SignalData<void()>(7, 4, QMC::AccessPublic, QMetaType::Void),
        // Method 'advance'
        QtMocHelpers::MethodData<void(double)>(8, 4, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 9 },
        }}),
        // Method 'jump'
        QtMocHelpers::MethodData<void(int)>(10, 4, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 11 },
        }}),
        // Method 'hold'
        QtMocHelpers::MethodData<void(int, double)>(12, 4, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 11 }, { QMetaType::Double, 13 },
        }}),
        // Method 'grab'
        QtMocHelpers::MethodData<bool(int)>(14, 4, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 15 },
        }}),
        // Method 'drag'
        QtMocHelpers::MethodData<void(double)>(16, 4, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 17 },
        }}),
        // Method 'pull'
        QtMocHelpers::MethodData<void(double)>(18, 4, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 13 },
        }}),
        // Method 'corner'
        QtMocHelpers::MethodData<QPointF(double) const>(19, 4, QMC::AccessPublic, 0x80000000 | 20, {{
            { QMetaType::Double, 13 },
        }}),
        // Method 'letGo'
        QtMocHelpers::MethodData<void(double)>(21, 4, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 22 },
        }}),
        // Method 'pagesAhead'
        QtMocHelpers::MethodData<QVariantList() const>(23, 4, QMC::AccessPublic, 0x80000000 | 24),
        // Method 'ready'
        QtMocHelpers::MethodData<bool() const>(25, 4, QMC::AccessPublic, QMetaType::Bool),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'width'
        QtMocHelpers::PropertyData<double>(26, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'height'
        QtMocHelpers::PropertyData<double>(27, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'block'
        QtMocHelpers::PropertyData<double>(28, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'pages'
        QtMocHelpers::PropertyData<int>(29, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'sheets'
        QtMocHelpers::PropertyData<int>(30, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'open'
        QtMocHelpers::PropertyData<double>(31, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 1),
        // property 'foreground'
        QtMocHelpers::PropertyData<double>(32, QMetaType::Double, QMC::DefaultPropertyFlags, 1),
        // property 'landed'
        QtMocHelpers::PropertyData<int>(33, QMetaType::Int, QMC::DefaultPropertyFlags, 2),
        // property 'resting'
        QtMocHelpers::PropertyData<int>(34, QMetaType::Int, QMC::DefaultPropertyFlags, 2),
        // property 'goal'
        QtMocHelpers::PropertyData<int>(35, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 3),
        // property 'moving'
        QtMocHelpers::PropertyData<bool>(36, QMetaType::Bool, QMC::DefaultPropertyFlags, 2),
        // property 'frontPos'
        QtMocHelpers::PropertyData<QVector3D>(37, 0x80000000 | 38, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 1),
        // property 'backPos'
        QtMocHelpers::PropertyData<QVector3D>(39, 0x80000000 | 38, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 1),
        // property 'frontAngle'
        QtMocHelpers::PropertyData<double>(40, QMetaType::Double, QMC::DefaultPropertyFlags, 1),
        // property 'backAngle'
        QtMocHelpers::PropertyData<double>(41, QMetaType::Double, QMC::DefaultPropertyFlags, 1),
        // property 'spineAngle'
        QtMocHelpers::PropertyData<double>(42, QMetaType::Double, QMC::DefaultPropertyFlags, 1),
        // property 'spineRound'
        QtMocHelpers::PropertyData<double>(43, QMetaType::Double, QMC::DefaultPropertyFlags, 1),
        // property 'frozen'
        QtMocHelpers::PropertyData<bool>(44, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 2),
        // property 'grabbed'
        QtMocHelpers::PropertyData<bool>(45, QMetaType::Bool, QMC::DefaultPropertyFlags, 2),
    };
    QtMocHelpers::UintData qt_enums {
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
    });
    return QtMocHelpers::metaObjectData<BookModel, void>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject BookModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9BookModelE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9BookModelE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN9BookModelE_t>.metaTypes,
    nullptr
} };

void BookModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<BookModel *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->sizeChanged(); break;
        case 1: _t->poseChanged(); break;
        case 2: _t->sheetsChanged(); break;
        case 3: _t->goalChanged(); break;
        case 4: _t->advance((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 5: _t->jump((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->hold((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[2]))); break;
        case 7: { bool _r = _t->grab((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 8: _t->drag((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 9: _t->pull((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 10: { QPointF _r = _t->corner((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QPointF*>(_a[0]) = std::move(_r); }  break;
        case 11: _t->letGo((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 12: { QVariantList _r = _t->pagesAhead();
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 13: { bool _r = _t->ready();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (BookModel::*)()>(_a, &BookModel::sizeChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (BookModel::*)()>(_a, &BookModel::poseChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (BookModel::*)()>(_a, &BookModel::sheetsChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (BookModel::*)()>(_a, &BookModel::goalChanged, 3))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<double*>(_v) = _t->m_w; break;
        case 1: *reinterpret_cast<double*>(_v) = _t->m_h; break;
        case 2: *reinterpret_cast<double*>(_v) = _t->m_t; break;
        case 3: *reinterpret_cast<int*>(_v) = _t->m_pages; break;
        case 4: *reinterpret_cast<int*>(_v) = _t->sheets(); break;
        case 5: *reinterpret_cast<double*>(_v) = _t->m_open; break;
        case 6: *reinterpret_cast<double*>(_v) = _t->topHeight(); break;
        case 7: *reinterpret_cast<int*>(_v) = _t->landed(); break;
        case 8: *reinterpret_cast<int*>(_v) = _t->resting(); break;
        case 9: *reinterpret_cast<int*>(_v) = _t->goal(); break;
        case 10: *reinterpret_cast<bool*>(_v) = _t->moving(); break;
        case 11: *reinterpret_cast<QVector3D*>(_v) = _t->frontPos(); break;
        case 12: *reinterpret_cast<QVector3D*>(_v) = _t->backPos(); break;
        case 13: *reinterpret_cast<double*>(_v) = _t->frontAngle(); break;
        case 14: *reinterpret_cast<double*>(_v) = _t->backAngle(); break;
        case 15: *reinterpret_cast<double*>(_v) = _t->spineAngle(); break;
        case 16: *reinterpret_cast<double*>(_v) = _t->spineRound(); break;
        case 17: *reinterpret_cast<bool*>(_v) = _t->m_frozen; break;
        case 18: *reinterpret_cast<bool*>(_v) = _t->grabbed(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setWidth(*reinterpret_cast<double*>(_v)); break;
        case 1: _t->setHeight(*reinterpret_cast<double*>(_v)); break;
        case 2: _t->setBlock(*reinterpret_cast<double*>(_v)); break;
        case 3: _t->setPages(*reinterpret_cast<int*>(_v)); break;
        case 5: _t->setOpen(*reinterpret_cast<double*>(_v)); break;
        case 9: _t->setGoal(*reinterpret_cast<int*>(_v)); break;
        case 17:
            if (QtMocHelpers::setProperty(_t->m_frozen, *reinterpret_cast<bool*>(_v)))
                Q_EMIT _t->sheetsChanged();
            break;
        default: break;
        }
    }
}

const QMetaObject *BookModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *BookModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9BookModelE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int BookModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 14;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 19;
    }
    return _id;
}

// SIGNAL 0
void BookModel::sizeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void BookModel::poseChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void BookModel::sheetsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void BookModel::goalChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
namespace {
struct qt_meta_tag_ZN8BookMeshE_t {};
} // unnamed namespace

template <> constexpr inline auto BookMesh::qt_create_metaobjectdata<qt_meta_tag_ZN8BookMeshE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "BookMesh",
        "QML.Element",
        "auto",
        "changed",
        "",
        "sheetChanged",
        "book",
        "BookModel*",
        "part",
        "Part",
        "slot",
        "sheet",
        "frontPage",
        "backPage",
        "LeftPage",
        "RightPage",
        "LeftStack",
        "RightStack",
        "FrontPaper",
        "BackPaper",
        "AirFront",
        "AirBack",
        "Cloth"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'changed'
        QtMocHelpers::SignalData<void()>(3, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'sheetChanged'
        QtMocHelpers::SignalData<void()>(5, 4, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'book'
        QtMocHelpers::PropertyData<BookModel*>(6, 0x80000000 | 7, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet, 0),
        // property 'part'
        QtMocHelpers::PropertyData<enum Part>(8, 0x80000000 | 9, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag, 0),
        // property 'slot'
        QtMocHelpers::PropertyData<int>(10, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'sheet'
        QtMocHelpers::PropertyData<int>(11, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 1),
        // property 'frontPage'
        QtMocHelpers::PropertyData<int>(12, QMetaType::Int, QMC::DefaultPropertyFlags, 1),
        // property 'backPage'
        QtMocHelpers::PropertyData<int>(13, QMetaType::Int, QMC::DefaultPropertyFlags, 1),
    };
    QtMocHelpers::UintData qt_enums {
        // enum 'Part'
        QtMocHelpers::EnumData<enum Part>(9, 9, QMC::EnumFlags{}).add({
            {   14, Part::LeftPage },
            {   15, Part::RightPage },
            {   16, Part::LeftStack },
            {   17, Part::RightStack },
            {   18, Part::FrontPaper },
            {   19, Part::BackPaper },
            {   20, Part::AirFront },
            {   21, Part::AirBack },
            {   22, Part::Cloth },
        }),
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
    });
    return QtMocHelpers::metaObjectData<BookMesh, void>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject BookMesh::staticMetaObject = { {
    QMetaObject::SuperData::link<Shape::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN8BookMeshE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN8BookMeshE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN8BookMeshE_t>.metaTypes,
    nullptr
} };

void BookMesh::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<BookMesh *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->changed(); break;
        case 1: _t->sheetChanged(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (BookMesh::*)()>(_a, &BookMesh::changed, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (BookMesh::*)()>(_a, &BookMesh::sheetChanged, 1))
            return;
    }
    if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 0:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< BookModel* >(); break;
        }
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<BookModel**>(_v) = _t->m_book; break;
        case 1: *reinterpret_cast<enum Part*>(_v) = _t->m_part; break;
        case 2: *reinterpret_cast<int*>(_v) = _t->m_slot; break;
        case 3: *reinterpret_cast<int*>(_v) = _t->m_sheet; break;
        case 4: *reinterpret_cast<int*>(_v) = _t->frontPage(); break;
        case 5: *reinterpret_cast<int*>(_v) = _t->backPage(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setBook(*reinterpret_cast<BookModel**>(_v)); break;
        case 1:
            if (QtMocHelpers::setProperty(_t->m_part, *reinterpret_cast<enum Part*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 2:
            if (QtMocHelpers::setProperty(_t->m_slot, *reinterpret_cast<int*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 3:
            if (QtMocHelpers::setProperty(_t->m_sheet, *reinterpret_cast<int*>(_v)))
                Q_EMIT _t->sheetChanged();
            break;
        default: break;
        }
    }
}

const QMetaObject *BookMesh::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *BookMesh::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN8BookMeshE_t>.strings))
        return static_cast<void*>(this);
    return Shape::qt_metacast(_clname);
}

int BookMesh::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = Shape::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 2)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 2;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
void BookMesh::changed()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void BookMesh::sheetChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
