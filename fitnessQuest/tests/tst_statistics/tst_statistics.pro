QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_statistics

INCLUDEPATH += ../../src/models ../../src/exercises

SOURCES += tst_statistics.cpp \
           ../../src/models/Statistics.cpp \
           ../../src/models/MuscleProgress.cpp \
           ../../src/models/Workout.cpp \
           ../../src/models/ExerciseDefinition.cpp \
           ../../src/models/ExerciseDatabase.cpp \
           ../../src/models/MuscleAdvice.cpp \
           ../../src/models/RecoveryDatabase.cpp \
           ../../src/models/CardioDatabase.cpp \
           ../../src/models/Set.cpp \
           ../../src/exercises/Exercise.cpp \
           ../../src/exercises/CardioExercise.cpp \
           ../../src/exercises/StrengthExercise.cpp

HEADERS += ../../src/models/Statistics.h \
           ../../src/models/MuscleProgress.h \
           ../../src/models/Workout.h \
           ../../src/models/ExerciseDefinition.h \
           ../../src/models/ExerciseDatabase.h \
           ../../src/models/MuscleAdvice.h \
           ../../src/models/Set.h \
           ../../src/exercises/Exercise.h \
           ../../src/exercises/StrengthExercise.h