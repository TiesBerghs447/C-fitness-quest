QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_set

INCLUDEPATH += ../../src/models

SOURCES += tst_set.cpp \
           ../../src/models/Set.cpp

HEADERS += ../../src/models/Set.h