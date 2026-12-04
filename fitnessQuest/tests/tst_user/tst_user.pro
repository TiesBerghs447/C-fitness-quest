QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_user

INCLUDEPATH += ../../src/models

SOURCES += tst_user.cpp \
           ../../src/models/User.cpp

HEADERS += ../../src/models/User.h