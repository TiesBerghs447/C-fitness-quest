QT += testlib
CONFIG += console testcase c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tst_usermanager

INCLUDEPATH += ../../src/models ../../src/managers ../../src/exercises

SOURCES += tst_usermanager.cpp \
           ../../src/managers/UserManager.cpp \
           ../../src/managers/SaveManager.cpp \
           ../../src/models/User.cpp \
           ../../src/models/Workout.cpp \
           ../../src/models/Set.cpp \
           ../../src/models/ExerciseDatabase.cpp \
           ../../src/models/RecoveryDatabase.cpp \
           ../../src/models/CardioDatabase.cpp \
           ../../src/models/ExerciseDefinition.cpp \
           ../../src/exercises/Exercise.cpp \
           ../../src/exercises/CardioExercise.cpp \
           ../../src/exercises/StrengthExercise.cpp

HEADERS += ../../src/managers/UserManager.h \
           ../../src/managers/SaveManager.h \
           ../../src/models/User.h \
           ../../src/models/Workout.h \
           ../../src/exercises/StrengthExercise.h