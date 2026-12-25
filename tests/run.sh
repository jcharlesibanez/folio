#!/usr/bin/env bash
# Builds and runs the page-turning test (needs a built project for the moc files)
cd "$(dirname "$(readlink -f "$0")")/.." || exit
inc=$(sed -n 's/^INCPATH *= *//p' build.mk); libs=$(sed -n 's/^LIBS *= *$(SUBLIBS) *//p' build.mk)
[[ -e /usr/lib/libQt6Quick3D.so.6 ]] || export LD_LIBRARY_PATH=$PWD/.deps/root/usr/lib
eval "g++ -std=c++20 -O2 -fPIC $inc tests/book.cpp build/book.o build/shapes.o build/moc_book.o build/moc_shapes.o -o build/test-book $libs" && build/test-book
