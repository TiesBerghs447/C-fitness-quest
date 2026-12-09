QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_achievements

INCLUDEPATH += ../../src/models ../../src/achievements

SOURCES += tst_achievements.cpp \
           ../../src/achievements/Achievements.cpp \
           ../../src/models/User.cpp

HEADERS += ../../src/achievements/Achievements.h \
           ../../src/models/User.h
