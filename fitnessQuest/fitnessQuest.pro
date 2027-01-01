QT += widgets serialport openglwidgets   # openglwidgets: QOpenGLWidget voor de 3D body map

CONFIG += c++17

# Uncomment om deprecated Qt functies te blokkeren
# DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

TARGET = FitnessQuest
TEMPLATE = app

# =========================
# Include directories
# =========================

INCLUDEPATH += \
    src \
    src/models \
    src/exercises \
    src/achievements \
    src/managers \
    src/ui \
    third_party/eigen   # Eigen 3.4.0 (alleen headers), voor ProgressPredictor

# =========================
# Source files
# =========================

SOURCES += \
    main.cpp \
    src/exercises/CardioExercise.cpp \
    src/exercises/StrengthExercise.cpp \
    src/managers/SaveManager.cpp \
    src/managers/SerialConnection.cpp \
    src/managers/UserManager.cpp \
    src/models/ExerciseDatabase.cpp \
    src/models/RecoveryDatabase.cpp \
    src/models/CardioDatabase.cpp \
    src/models/ProgressPredictor.cpp \
    src/models/ObjLoader.cpp \
    src/models/MuscleAdvice.cpp \
    src/models/ExerciseDefinition.cpp \
    src/models/MuscleProgress.cpp \
    src/models/Set.cpp \
    src/ui/DashboardWidget.cpp \
    src/ui/AchievementsWidget.cpp \
    src/ui/HistoryWidget.cpp \
    src/ui/CardioBlockWidget.cpp \
    src/ui/StatisticsWidget.cpp \
    src/ui/BodyMapWidget.cpp \
    src/ui/BodyMapPanel.cpp \
    src/ui/Theme.cpp \
    src/ui/ExerciseBlockWidget.cpp \
    src/ui/ExerciseSearchDialog.cpp \
    src/ui/WorkoutWidget.cpp \
    src/ui/mainwindow.cpp \
    src/ui/LoginWidget.cpp \
    src/models/User.cpp \
    src/models/Workout.cpp \
    src/models/Statistics.cpp \
    src/exercises/Exercise.cpp \
    src/achievements/Achievements.cpp

# =========================
# Header files
# =========================

HEADERS += \
    src/exercises/CardioExercise.h \
    src/exercises/StrengthExercise.h \
    src/managers/SaveManager.h \
    src/managers/SerialConnection.h \
    src/managers/UserManager.h \
    src/models/ExerciseCategory.h \
    src/models/ExerciseDatabase.h \
    src/models/RecoveryDatabase.h \
    src/models/CardioDatabase.h \
    src/models/ProgressPredictor.h \
    src/models/ObjLoader.h \
    src/models/MuscleAdvice.h \
    src/models/ExerciseDefinition.h \
    src/models/Muscle.h \
    src/models/MuscleGroup.h \
    src/models/WorkoutPreset.h \
    src/models/MuscleProgress.h \
    src/models/Set.h \
    src/models/Utils.h \
    src/ui/DashboardWidget.h \
    src/ui/AchievementsWidget.h \
    src/ui/HistoryWidget.h \
    src/ui/CardioBlockWidget.h \
    src/ui/StatisticsWidget.h \
    src/ui/BodyMapWidget.h \
    src/ui/BodyMapPanel.h \
    src/ui/Theme.h \
    src/ui/ExerciseBlockWidget.h \
    src/ui/ExerciseSearchDialog.h \
    src/ui/WorkoutWidget.h \
    src/ui/mainwindow.h \
    src/ui/LoginWidget.h \
    src/models/User.h \
    src/models/Workout.h \
    src/models/Statistics.h \
    src/exercises/Exercise.h \
    src/achievements/Achievements.h

# =========================
# UI files
# =========================

FORMS += \
    src/ui/mainwindow.ui

# =========================
# Resources
# =========================

RESOURCES += resources/resources.qrc   # shaders en 3D-model zitten in het programma zelf

# =========================
# Deployment
# =========================

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin

!isEmpty(target.path): INSTALLS += target