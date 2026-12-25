QT += quick quickcontrols2 multimedia gui-private network
CONFIG += c++20 release link_pkgconfig
CONFIG -= debug_and_release link_prl
PKGCONFIG += poppler-qt6
TARGET = folio
OBJECTS_DIR = build
MOC_DIR = build
RCC_DIR = build
QMAKE_CXXFLAGS += -Wall -Wextra
# Quick 3D: the system package when installed, otherwise the unpacked copy in .deps
exists(/usr/include/qt6/QtQuick3D) {
    INCLUDEPATH += /usr/include/qt6/QtQuick3D
    LIBS += -lQt6Quick3D
} else {
    DEPS = $$PWD/.deps/root/usr
    INCLUDEPATH += $$DEPS/include/qt6 $$DEPS/include/qt6/QtQuick3D
    LIBS += -L$$DEPS/lib -lQt6Quick3D -Wl,-rpath-link,$$DEPS/lib
}
HEADERS += src/shapes.h src/book.h src/pdf.h src/library.h src/shot.h
SOURCES += src/main.cpp src/shapes.cpp src/book.cpp src/pdf.cpp src/library.cpp src/shot.cpp
