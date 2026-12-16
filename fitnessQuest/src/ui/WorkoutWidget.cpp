#include "WorkoutWidget.h"
#include "ExerciseDatabase.h"

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QDate>
#include <QTime>
#include <QTimer>

namespace fq
{
WorkoutWidget::WorkoutWidget(QWidget* parent)
    : QWidget(parent)
{
    // Vereiste 45: useful container class
    // getAllExercises() geeft een std::vector terug. We lopen er doorheen en zetten elke naam in de keuzelijst.
    exerciseCombo = new QComboBox(this);
    definitions = ExerciseDatabase::getAllExercises();

    for (const ExerciseDefinition& exercise : definitions)
    {
        exerciseCombo->addItem(QString::fromStdString(exercise.getName()));
    }

    // Vereiste 40: 2 useful and correct smart pointers
    // De workout wordt gedeeld met de gebruiker (shared_ptr): het scherm en de gebruiker mogen hem
    // allebei vasthouden, en hij verdwijnt pas als niemand hem meer nodig heeft.
    workout = std::make_shared<Workout>(QDate::currentDate());

    weightEdit = new QDoubleSpinBox(this);
    weightEdit->setRange(0.0, 500.0);
    weightEdit->setSuffix(" kg");
    weightEdit->setSingleStep(2.5);

    repsEdit = new QSpinBox(this);
    repsEdit->setRange(1, 100);
    repsEdit->setValue(10);

    rpeEdit = new QSpinBox(this);
    rpeEdit->setRange(0, 10);

    addSetButton = new QPushButton("Set toevoegen", this);
    setList = new QListWidget(this);

    saveButton = new QPushButton("Workout opslaan", this);

    // De timer tikt elke seconde en telt de duur van de workout omhoog.
    timerLabel = new QLabel("00:00:00", this);
    startButton = new QPushButton("Start workout", this);
    timer = new QTimer(this);

    auto* form = new QFormLayout();
    form->addRow("Oefening", exerciseCombo);
    form->addRow("Gewicht", weightEdit);
    form->addRow("Herhalingen", repsEdit);
    form->addRow("RPE (0-10)", rpeEdit);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(timerLabel);
    layout->addWidget(startButton);
    layout->addWidget(new QLabel("Workout invoeren", this));
    layout->addLayout(form);
    layout->addWidget(addSetButton);

    // Vereiste 52: useful usage of signals/slots
    // Een klik op de knop roept onAddSetClicked aan, zodat de ingevulde set aan de lijst wordt toegevoegd.
    connect(addSetButton, &QPushButton::clicked, this, &WorkoutWidget::onAddSetClicked);

    layout->addWidget(setList);

    layout->addWidget(saveButton);
    connect(saveButton, &QPushButton::clicked, this, &WorkoutWidget::onSaveClicked);
    connect(startButton, &QPushButton::clicked, this, &WorkoutWidget::onStartClicked);
    connect(timer, &QTimer::timeout, this, &WorkoutWidget::onTimerTick);
}

void WorkoutWidget::onAddSetClicked()
{
    int index = exerciseCombo->currentIndex();
    if (index < 0)
    {
        return;
    }

    // Vereiste 6: useful and correct object composition (explain why)
    // Sets van dezelfde oefening horen bij één StrengthExercise. Kies je een andere oefening, dan
    // begint er een nieuwe StrengthExercise die aan de workout wordt toegevoegd (aggregatie).
    if (!currentExercise || index != currentIndex)
    {
        auto definition = std::make_shared<const ExerciseDefinition>(definitions.at(static_cast<size_t>(index)));
        currentExercise = std::make_shared<StrengthExercise>(definition);
        workout->addExercise(currentExercise);
        currentIndex = index;
    }

    Set set(weightEdit->value(),
            static_cast<std::uint8_t>(repsEdit->value()),
            static_cast<std::uint8_t>(rpeEdit->value()));
    currentExercise->addSet(set);

    setList->addItem(QString("%1: %2 kg x %3 (RPE %4)")
                         .arg(exerciseCombo->currentText())
                         .arg(set.getWeightKg())
                         .arg(static_cast<int>(set.getReps()))
                         .arg(static_cast<int>(set.getRpe())));
}

void WorkoutWidget::onSaveClicked()
{
    if (workout->getExerciseCount() == 0)
    {
        return;   // lege workout opslaan heeft geen zin
    }

    emit workoutSaved(workout);

    // Daarna beginnen we met een lege workout voor de volgende training.
    workout = std::make_shared<Workout>(QDate::currentDate());
    currentExercise.reset();
    currentIndex = -1;
    setList->clear();

    // De timer stopt en begint bij de volgende workout weer op nul.
    timer->stop();
    elapsedSeconds = 0;
    updateTimerLabel();
    startButton->setEnabled(true);
}

void WorkoutWidget::onStartClicked()
{
    elapsedSeconds = 0;
    updateTimerLabel();
    timer->start(1000);   // 1000 ms = elke seconde een tik
    startButton->setEnabled(false);
}

void WorkoutWidget::onTimerTick()
{
    ++elapsedSeconds;
    updateTimerLabel();
}

void WorkoutWidget::updateTimerLabel()
{
    timerLabel->setText(QTime(0, 0).addSecs(elapsedSeconds).toString("hh:mm:ss"));
}
}
