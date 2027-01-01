QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_achievements

INCLUDEPATH += ../../src/models ../../src/achievements ../../src/exercises

SOURCES += tst_achievements.cpp \
           ../../src/achievements/Achievements.cpp \
           ../../src/models/User.cpp \
           ../../src/models/Workout.cpp \
           ../../src/models/Set.cpp \
           ../../src/models/ExerciseDefinition.cpp \
           ../../src/exercises/Exercise.cpp \
           ../../src/exercises/StrengthExercise.cpp \
           ../../src/exercises/CardioExercise.cpp

HEADERS += ../../src/achievements/Achievements.h \
           ../../src/models/User.h
