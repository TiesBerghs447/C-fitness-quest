QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_savemanager

INCLUDEPATH += ../../src/models ../../src/managers

SOURCES += tst_savemanager.cpp \
           ../../src/managers/SaveManager.cpp \
           ../../src/models/User.cpp

HEADERS += ../../src/managers/SaveManager.h \
           ../../src/models/User.h