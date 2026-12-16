#ifndef WORKOUTWIDGET_H
#define WORKOUTWIDGET_H

#include <memory>
#include <vector>

#include <QWidget>

#include "ExerciseDefinition.h"
#include "StrengthExercise.h"
#include "Workout.h"

class QDoubleSpinBox;
class QSpinBox;
class QPushButton;
class QListWidget;
class QLabel;
class QTimer;

namespace fq
{
// Vereiste 51: useful Qt class (self made)
// Eigen Qt-klasse voor het invoeren van een workout. Hij erft van QWidget, dus hij is een
// scherm dat het hoofdvenster in de stack kan zetten.
class WorkoutWidget : public QWidget
{
    Q_OBJECT

public:
    explicit WorkoutWidget(QWidget* parent = nullptr);

signals:
    // Het scherm weet niets van gebruikers: het meldt alleen dat er een workout klaar is.
    void workoutSaved(std::shared_ptr<Workout> workout);

private slots:
    void onAddSetClicked();
    void onSaveClicked();
    void onStartClicked();
    void onTimerTick();
    void onSearchClicked();

private:
    QLabel* exerciseLabel;       // toont de gekozen oefening
    int selectedIndex = 0;       // plek van de gekozen oefening in definitions
    QDoubleSpinBox* weightEdit;
    QSpinBox* repsEdit;
    QSpinBox* rpeEdit;
    QPushButton* addSetButton;
    QListWidget* setList;
    QPushButton* saveButton;
    QLabel* timerLabel;
    QPushButton* startButton;
    QTimer* timer;
    int elapsedSeconds = 0;
    void updateTimerLabel();
    std::vector<ExerciseDefinition> definitions;
    std::shared_ptr<Workout> workout;
    std::shared_ptr<StrengthExercise> currentExercise;
    int currentIndex = -1;
    QPushButton* searchButton;
};
}
#endif // WORKOUTWIDGET_H