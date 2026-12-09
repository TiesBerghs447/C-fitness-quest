QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_usermanager

INCLUDEPATH += ../../src/models ../../src/managers

SOURCES += tst_usermanager.cpp \
           ../../src/managers/UserManager.cpp \
           ../../src/managers/SaveManager.cpp \
           ../../src/models/User.cpp

HEADERS += ../../src/managers/UserManager.h \
           ../../src/managers/SaveManager.h \
           ../../src/models/User.h
