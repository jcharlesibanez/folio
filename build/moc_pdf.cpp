/****************************************************************************
** Meta object code from reading C++ file 'pdf.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../src/pdf.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pdf.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN12CoverTextureE_t {};
} // unnamed namespace

template <> constexpr inline auto CoverTexture::qt_create_metaobjectdata<qt_meta_tag_ZN12CoverTextureE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "CoverTexture",
        "QML.Element",
        "auto",
        "changed",
        "",
        "readyChanged",
        "path",
        "title",
        "blank",
        "aspect",
        "pixels",
        "ready"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'changed'
        QtMocHelpers::SignalData<void()>(3, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'readyChanged'
        QtMocHelpers::SignalData<void()>(5, 4, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'path'
        QtMocHelpers::PropertyData<QString>(6, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'title'
        QtMocHelpers::PropertyData<QString>(7, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'blank'
        QtMocHelpers::PropertyData<bool>(8, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'aspect'
        QtMocHelpers::PropertyData<qreal>(9, QMetaType::QReal, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'pixels'
        QtMocHelpers::PropertyData<int>(10, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'ready'
        QtMocHelpers::PropertyData<bool>(11, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 1),
    };
    QtMocHelpers::UintData qt_enums {
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
    });
    return QtMocHelpers::metaObjectData<CoverTexture, void>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject CoverTexture::staticMetaObject = { {
    QMetaObject::SuperData::link<QQuick3DTextureData::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12CoverTextureE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12CoverTextureE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN12CoverTextureE_t>.metaTypes,
    nullptr
} };

void CoverTexture::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<CoverTexture *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->changed(); break;
        case 1: _t->readyChanged(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (CoverTexture::*)()>(_a, &CoverTexture::changed, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (CoverTexture::*)()>(_a, &CoverTexture::readyChanged, 1))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QString*>(_v) = _t->m_path; break;
        case 1: *reinterpret_cast<QString*>(_v) = _t->m_title; break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->m_blank; break;
        case 3: *reinterpret_cast<qreal*>(_v) = _t->m_aspect; break;
        case 4: *reinterpret_cast<int*>(_v) = _t->m_pixels; break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->m_ready; break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0:
            if (QtMocHelpers::setProperty(_t->m_path, *reinterpret_cast<QString*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 1:
            if (QtMocHelpers::setProperty(_t->m_title, *reinterpret_cast<QString*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 2:
            if (QtMocHelpers::setProperty(_t->m_blank, *reinterpret_cast<bool*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 3:
            if (QtMocHelpers::setProperty(_t->m_aspect, *reinterpret_cast<qreal*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 4:
            if (QtMocHelpers::setProperty(_t->m_pixels, *reinterpret_cast<int*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 5:
            if (QtMocHelpers::setProperty(_t->m_ready, *reinterpret_cast<bool*>(_v)))
                Q_EMIT _t->readyChanged();
            break;
        default: break;
        }
    }
}

const QMetaObject *CoverTexture::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CoverTexture::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12CoverTextureE_t>.strings))
        return static_cast<void*>(this);
    return QQuick3DTextureData::qt_metacast(_clname);
}

int CoverTexture::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QQuick3DTextureData::qt_metacall(_c, _id, _a);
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
void CoverTexture::changed()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void CoverTexture::readyChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
namespace {
struct qt_meta_tag_ZN11PageTextureE_t {};
} // unnamed namespace

template <> constexpr inline auto PageTexture::qt_create_metaobjectdata<qt_meta_tag_ZN11PageTextureE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "PageTexture",
        "QML.Element",
        "auto",
        "marksChanged",
        "",
        "changed",
        "shown",
        "path",
        "page",
        "aspect",
        "pixels",
        "region",
        "QRectF",
        "marks",
        "QVariantList",
        "markFirst",
        "priority",
        "shownPage",
        "shownRegion"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'marksChanged'
        QtMocHelpers::SignalData<void()>(3, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'changed'
        QtMocHelpers::SignalData<void()>(5, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'shown'
        QtMocHelpers::SignalData<void()>(6, 4, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'path'
        QtMocHelpers::PropertyData<QString>(7, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 1),
        // property 'page'
        QtMocHelpers::PropertyData<int>(8, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 1),
        // property 'aspect'
        QtMocHelpers::PropertyData<qreal>(9, QMetaType::QReal, QMC::DefaultPropertyFlags | QMC::Writable, 1),
        // property 'pixels'
        QtMocHelpers::PropertyData<int>(10, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 1),
        // property 'region'
        QtMocHelpers::PropertyData<QRectF>(11, 0x80000000 | 12, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag, 1),
        // property 'marks'
        QtMocHelpers::PropertyData<QVariantList>(13, 0x80000000 | 14, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag, 0),
        // property 'markFirst'
        QtMocHelpers::PropertyData<bool>(15, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'priority'
        QtMocHelpers::PropertyData<int>(16, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable),
        // property 'shownPage'
        QtMocHelpers::PropertyData<int>(17, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 2),
        // property 'shownRegion'
        QtMocHelpers::PropertyData<QRectF>(18, 0x80000000 | 12, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag, 2),
    };
    QtMocHelpers::UintData qt_enums {
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
    });
    return QtMocHelpers::metaObjectData<PageTexture, void>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject PageTexture::staticMetaObject = { {
    QMetaObject::SuperData::link<QQuick3DTextureData::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11PageTextureE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11PageTextureE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN11PageTextureE_t>.metaTypes,
    nullptr
} };

void PageTexture::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<PageTexture *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->marksChanged(); break;
        case 1: _t->changed(); break;
        case 2: _t->shown(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (PageTexture::*)()>(_a, &PageTexture::marksChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (PageTexture::*)()>(_a, &PageTexture::changed, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (PageTexture::*)()>(_a, &PageTexture::shown, 2))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QString*>(_v) = _t->m_path; break;
        case 1: *reinterpret_cast<int*>(_v) = _t->m_page; break;
        case 2: *reinterpret_cast<qreal*>(_v) = _t->m_aspect; break;
        case 3: *reinterpret_cast<int*>(_v) = _t->m_pixels; break;
        case 4: *reinterpret_cast<QRectF*>(_v) = _t->m_region; break;
        case 5: *reinterpret_cast<QVariantList*>(_v) = _t->m_marks; break;
        case 6: *reinterpret_cast<bool*>(_v) = _t->m_markFirst; break;
        case 7: *reinterpret_cast<int*>(_v) = _t->m_priority; break;
        case 8: *reinterpret_cast<int*>(_v) = _t->m_shownPage; break;
        case 9: *reinterpret_cast<QRectF*>(_v) = _t->m_shownRegion; break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0:
            if (QtMocHelpers::setProperty(_t->m_path, *reinterpret_cast<QString*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 1:
            if (QtMocHelpers::setProperty(_t->m_page, *reinterpret_cast<int*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 2:
            if (QtMocHelpers::setProperty(_t->m_aspect, *reinterpret_cast<qreal*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 3:
            if (QtMocHelpers::setProperty(_t->m_pixels, *reinterpret_cast<int*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 4:
            if (QtMocHelpers::setProperty(_t->m_region, *reinterpret_cast<QRectF*>(_v)))
                Q_EMIT _t->changed();
            break;
        case 5:
            if (QtMocHelpers::setProperty(_t->m_marks, *reinterpret_cast<QVariantList*>(_v)))
                Q_EMIT _t->marksChanged();
            break;
        case 6:
            if (QtMocHelpers::setProperty(_t->m_markFirst, *reinterpret_cast<bool*>(_v)))
                Q_EMIT _t->marksChanged();
            break;
        case 7: QtMocHelpers::setProperty(_t->m_priority, *reinterpret_cast<int*>(_v)); break;
        case 8:
            if (QtMocHelpers::setProperty(_t->m_shownPage, *reinterpret_cast<int*>(_v)))
                Q_EMIT _t->shown();
            break;
        case 9:
            if (QtMocHelpers::setProperty(_t->m_shownRegion, *reinterpret_cast<QRectF*>(_v)))
                Q_EMIT _t->shown();
            break;
        default: break;
        }
    }
}

const QMetaObject *PageTexture::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PageTexture::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11PageTextureE_t>.strings))
        return static_cast<void*>(this);
    return QQuick3DTextureData::qt_metacast(_clname);
}

int PageTexture::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QQuick3DTextureData::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 3;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void PageTexture::marksChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void PageTexture::changed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void PageTexture::shown()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
namespace {
struct qt_meta_tag_ZN7PdfTextE_t {};
} // unnamed namespace

template <> constexpr inline auto PdfText::qt_create_metaobjectdata<qt_meta_tag_ZN7PdfTextE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "PdfText",
        "QML.Element",
        "auto",
        "pathChanged",
        "",
        "chaptersChanged",
        "hitsChanged",
        "found",
        "finished",
        "find",
        "text",
        "fromPage",
        "clear",
        "step",
        "by",
        "page",
        "where",
        "QRectF",
        "marks",
        "QVariantList",
        "holdsCurrent",
        "path",
        "chapters",
        "query",
        "count",
        "current",
        "searching",
        "version"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'pathChanged'
        QtMocHelpers::SignalData<void()>(3, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'chaptersChanged'
        QtMocHelpers::SignalData<void()>(5, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'hitsChanged'
        QtMocHelpers::SignalData<void()>(6, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'found'
        QtMocHelpers::SignalData<void()>(7, 4, QMC::AccessPublic, QMetaType::Void),
        // Signal 'finished'
        QtMocHelpers::SignalData<void()>(8, 4, QMC::AccessPublic, QMetaType::Void),
        // Method 'find'
        QtMocHelpers::MethodData<void(const QString &, int)>(9, 4, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 10 }, { QMetaType::Int, 11 },
        }}),
        // Method 'clear'
        QtMocHelpers::MethodData<void()>(12, 4, QMC::AccessPublic, QMetaType::Void),
        // Method 'step'
        QtMocHelpers::MethodData<bool(int)>(13, 4, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 14 },
        }}),
        // Method 'page'
        QtMocHelpers::MethodData<int() const>(15, 4, QMC::AccessPublic, QMetaType::Int),
        // Method 'where'
        QtMocHelpers::MethodData<QRectF() const>(16, 4, QMC::AccessPublic, 0x80000000 | 17),
        // Method 'marks'
        QtMocHelpers::MethodData<QVariantList(int) const>(18, 4, QMC::AccessPublic, 0x80000000 | 19, {{
            { QMetaType::Int, 15 },
        }}),
        // Method 'holdsCurrent'
        QtMocHelpers::MethodData<bool(int) const>(20, 4, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 15 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'path'
        QtMocHelpers::PropertyData<QString>(21, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'chapters'
        QtMocHelpers::PropertyData<QVariantList>(22, 0x80000000 | 19, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag, 1),
        // property 'query'
        QtMocHelpers::PropertyData<QString>(23, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 2),
        // property 'count'
        QtMocHelpers::PropertyData<int>(24, QMetaType::Int, QMC::DefaultPropertyFlags, 2),
        // property 'current'
        QtMocHelpers::PropertyData<int>(25, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 2),
        // property 'searching'
        QtMocHelpers::PropertyData<bool>(26, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 2),
        // property 'version'
        QtMocHelpers::PropertyData<int>(27, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 2),
    };
    QtMocHelpers::UintData qt_enums {
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
    });
    return QtMocHelpers::metaObjectData<PdfText, void>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject PdfText::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7PdfTextE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7PdfTextE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN7PdfTextE_t>.metaTypes,
    nullptr
} };

void PdfText::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<PdfText *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->pathChanged(); break;
        case 1: _t->chaptersChanged(); break;
        case 2: _t->hitsChanged(); break;
        case 3: _t->found(); break;
        case 4: _t->finished(); break;
        case 5: _t->find((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 6: _t->clear(); break;
        case 7: { bool _r = _t->step((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 8: { int _r = _t->page();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 9: { QRectF _r = _t->where();
            if (_a[0]) *reinterpret_cast<QRectF*>(_a[0]) = std::move(_r); }  break;
        case 10: { QVariantList _r = _t->marks((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 11: { bool _r = _t->holdsCurrent((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (PdfText::*)()>(_a, &PdfText::pathChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (PdfText::*)()>(_a, &PdfText::chaptersChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (PdfText::*)()>(_a, &PdfText::hitsChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (PdfText::*)()>(_a, &PdfText::found, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (PdfText::*)()>(_a, &PdfText::finished, 4))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QString*>(_v) = _t->path(); break;
        case 1: *reinterpret_cast<QVariantList*>(_v) = _t->m_chapters; break;
        case 2: *reinterpret_cast<QString*>(_v) = _t->m_query; break;
        case 3: *reinterpret_cast<int*>(_v) = _t->count(); break;
        case 4: *reinterpret_cast<int*>(_v) = _t->m_current; break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->m_searching; break;
        case 6: *reinterpret_cast<int*>(_v) = _t->m_version; break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setPath(*reinterpret_cast<QString*>(_v)); break;
        case 1:
            if (QtMocHelpers::setProperty(_t->m_chapters, *reinterpret_cast<QVariantList*>(_v)))
                Q_EMIT _t->chaptersChanged();
            break;
        case 2:
            if (QtMocHelpers::setProperty(_t->m_query, *reinterpret_cast<QString*>(_v)))
                Q_EMIT _t->hitsChanged();
            break;
        case 4:
            if (QtMocHelpers::setProperty(_t->m_current, *reinterpret_cast<int*>(_v)))
                Q_EMIT _t->hitsChanged();
            break;
        case 5:
            if (QtMocHelpers::setProperty(_t->m_searching, *reinterpret_cast<bool*>(_v)))
                Q_EMIT _t->hitsChanged();
            break;
        case 6:
            if (QtMocHelpers::setProperty(_t->m_version, *reinterpret_cast<int*>(_v)))
                Q_EMIT _t->hitsChanged();
            break;
        default: break;
        }
    }
}

const QMetaObject *PdfText::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PdfText::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7PdfTextE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int PdfText::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 12;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void PdfText::pathChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void PdfText::chaptersChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void PdfText::hitsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void PdfText::found()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void PdfText::finished()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}
QT_WARNING_POP
