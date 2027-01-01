QT += testlib widgets
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_theme

INCLUDEPATH += ../../src/ui

SOURCES += tst_theme.cpp \
           ../../src/ui/Theme.cpp

HEADERS += ../../src/ui/Theme.h
