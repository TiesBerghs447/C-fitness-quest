QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_user

INCLUDEPATH += ../../src/models ../../src/exercises

SOURCES += tst_user.cpp \
           ../../src/models/User.cpp \
           ../../src/models/Workout.cpp \
           ../../src/models/ExerciseDefinition.cpp \
           ../../src/exercises/Exercise.cpp

HEADERS += ../../src/models/User.h