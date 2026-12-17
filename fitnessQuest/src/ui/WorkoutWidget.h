#ifndef WORKOUTWIDGET_H
#define WORKOUTWIDGET_H

#include <memory>
#include <vector>

#include <QWidget>

#include "ExerciseDefinition.h"
#include "StrengthExercise.h"
#include "Workout.h"

class QLabel;
class QPushButton;
class QTimer;
class QVBoxLayout;

namespace fq
{
class ExerciseBlockWidget;
class CardioBlockWidget;

// Vereiste 51: useful Qt class (self made)
// Eigen Qt-klasse voor het invoeren van een workout. Hij erft van QWidget, dus hij is een
// scherm dat het hoofdvenster in de stack kan zetten. Per oefening staat er een blok in.
class WorkoutWidget : public QWidget
{
    Q_OBJECT

public:
    explicit WorkoutWidget(QWidget* parent = nullptr);

    bool isRunning() const;   // true zolang de workouttimer loopt

signals:
    // Het scherm weet niets van gebruikers: het meldt alleen dat er een workout klaar is.
    void workoutSaved(std::shared_ptr<Workout> workout);

    // Rustsignalen van de blokken, doorgegeven aan het hoofdvenster
    void workoutStarted();
    void restStarted(int seconds);
    void restFinished();

    // Duur (hh:mm:ss) en totaal volume, elke seconde en bij elke wijziging (voor het PSoC-scherm)
    void statsChanged(const QString& duration, double volumeKg);

private slots:
    void onAddExerciseClicked();
    void onSaveClicked();
    void onStartClicked();
    void onTimerTick();
    void updateVolume();

private:
    // Geeft nullptr als de naam niet in de lijst staat
    const ExerciseDefinition* findDefinition(const QString& name) const;
    void updateTimerLabel();

    QLabel* timerLabel;
    QLabel* volumeLabel;
    QPushButton* startButton;
    QPushButton* saveButton;
    QPushButton* addExerciseButton;
    QTimer* timer;
    int elapsedSeconds = 0;

    QVBoxLayout* blocksLayout;
    std::vector<ExerciseBlockWidget*> blocks;   // de blokken zelf zijn eigendom van Qt (parent)
    std::vector<CardioBlockWidget*> cardioBlocks;
    std::vector<ExerciseDefinition> definitions;
};
}
#endif // WORKOUTWIDGET_H