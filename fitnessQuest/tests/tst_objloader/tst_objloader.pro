QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_objloader

INCLUDEPATH += ../../src/models

SOURCES += tst_objloader.cpp \
           ../../src/models/ObjLoader.cpp

HEADERS += ../../src/models/ObjLoader.h \
           ../../src/models/Muscle.h
