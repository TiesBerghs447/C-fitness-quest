QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_progresspredictor

INCLUDEPATH += ../../src/models ../../src/exercises ../../third_party/eigen

SOURCES += tst_progresspredictor.cpp \
           ../../src/models/ProgressPredictor.cpp \
           ../../src/models/User.cpp \
           ../../src/models/Workout.cpp \
           ../../src/models/Set.cpp \
           ../../src/models/ExerciseDefinition.cpp \
           ../../src/exercises/Exercise.cpp \
           ../../src/exercises/StrengthExercise.cpp

HEADERS += ../../src/models/ProgressPredictor.h
