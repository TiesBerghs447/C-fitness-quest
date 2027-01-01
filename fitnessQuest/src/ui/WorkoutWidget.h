#ifndef WORKOUTWIDGET_H
#define WORKOUTWIDGET_H

#include <memory>
#include <vector>

#include <QWidget>

#include "ExerciseDefinition.h"
#include "StrengthExercise.h"
#include "Workout.h"
#include "WorkoutPreset.h"

class QComboBox;
class QLabel;
class QPushButton;
class QTimer;
class QVBoxLayout;

namespace fq
{
class ExerciseBlockWidget;
class CardioBlockWidget;
class BodyMapWidget;

// Vereiste 51: useful Qt class (self made)
// Eigen Qt-klasse voor het invoeren van een workout. Hij erft van QWidget, dus hij is een
// scherm dat het hoofdvenster in de stack kan zetten. Per oefening staat er een blok in.
class WorkoutWidget : public QWidget
{
    Q_OBJECT

public:
    explicit WorkoutWidget(QWidget* parent = nullptr);

    bool isRunning() const;   // true zolang de workouttimer loopt

    // De presets van de ingelogde gebruiker in de keuzelijst zetten
    void setPresets(const std::vector<WorkoutPreset>& presets);

    // Lichaamsgewicht van de gebruiker, voor de belasting van oefeningen met eigen gewicht
    void setBodyWeight(double kg);

public slots:
    void addExercise(const QString& name);   // blok onderaan toevoegen, bv. vanuit de body map
    void clearWorkout();                     // alle blokken weg en de timer op nul, zonder op te slaan

signals:
    // Het scherm weet niets van gebruikers: het meldt alleen dat er een workout klaar is.
    void workoutSaved(std::shared_ptr<Workout> workout);

    // Ook presets bewaart het scherm niet zelf: het hoofdvenster zet ze bij de gebruiker.
    void presetSaved(const WorkoutPreset& preset);
    void presetRemoved(const QString& name);

    // Rustsignalen van de blokken, doorgegeven aan het hoofdvenster
    void workoutStarted();
    void workoutDiscarded();   // niet-opgeslagen workout weggegooid
    void restStarted(int seconds);
    void restFinished();

    // Duur (hh:mm:ss) en totaal volume, elke seconde en bij elke wijziging (voor het PSoC-scherm)
    void statsChanged(const QString& duration, double volumeKg);

    // Spier aangeklikt op de body map (voor het TFT-scherm)
    void muscleShown(const QString& name, int percent, double sets);

private slots:
    void onAddExerciseClicked();
    void onSaveClicked();
    void onDiscardClicked();
    void onStartClicked();
    void onTimerTick();
    void updateVolume();
    void onLoadPresetClicked();
    void onSavePresetClicked();
    void onRemovePresetClicked();

private:
    void removeBlock(QWidget* block, bool hasDoneWork);   // vraagt eerst bevestiging als er al iets is afgevinkt
    // Geeft nullptr als de naam niet in de lijst staat
    const ExerciseDefinition* findDefinition(const QString& name) const;
    void updateTimerLabel();
    std::shared_ptr<Workout> buildWorkout() const;   // blokken op het scherm als Workout
    void addBlock(const QString& name, int sets = 1);   // kracht- of cardioblok onderaan toevoegen

    QLabel* timerLabel;
    QLabel* volumeLabel;
    QPushButton* startButton;
    QPushButton* saveButton;
    QPushButton* addExerciseButton;
    QComboBox* presetCombo;
    QPushButton* loadPresetButton;
    QPushButton* savePresetButton;
    QPushButton* removePresetButton;
    std::vector<WorkoutPreset> presets;   // kopie van de presets van de gebruiker
    QTimer* timer;
    int elapsedSeconds = 0;
    double bodyWeightKg = 0.0;
    BodyMapWidget* bodyMap;   // kleurt live de spieren van de afgevinkte sets

    QVBoxLayout* blocksLayout;
    std::vector<ExerciseBlockWidget*> blocks;   // de blokken zelf zijn eigendom van Qt (parent)
    std::vector<CardioBlockWidget*> cardioBlocks;
    std::vector<ExerciseDefinition> definitions;
};
}
#endif // WORKOUTWIDGET_H