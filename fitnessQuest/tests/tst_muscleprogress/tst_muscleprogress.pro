QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_muscleprogress

INCLUDEPATH += ../../src/models

SOURCES += tst_muscleprogress.cpp \
           ../../src/models/MuscleProgress.cpp

HEADERS += ../../src/models/MuscleProgress.h