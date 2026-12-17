#include "WorkoutWidget.h"
#include "ExerciseBlockWidget.h"
#include "CardioBlockWidget.h"
#include "CardioExercise.h"
#include "ExerciseDatabase.h"
#include "ExerciseSearchDialog.h"

#include <QDate>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QTime>
#include <QTimer>
#include <QVBoxLayout>

namespace fq
{
WorkoutWidget::WorkoutWidget(QWidget* parent)
    : QWidget(parent)
{
    // Vereiste 45: useful container class
    // getAllExercises() geeft een std::vector terug. We zoeken er de gekozen oefening in op naam.
    definitions = ExerciseDatabase::getAllExercises();

    // De timer tikt elke seconde en telt de duur van de workout omhoog.
    timerLabel = new QLabel("00:00:00", this);
    volumeLabel = new QLabel("Volume: 0 kg", this);
    startButton = new QPushButton("Start workout", this);
    saveButton = new QPushButton("Workout opslaan", this);
    addExerciseButton = new QPushButton("+ Oefening toevoegen", this);
    timer = new QTimer(this);

    // De blokken staan in een scrollgebied, zodat er genoeg oefeningen passen.
    // De stretch onderaan duwt de blokken naar boven; nieuwe blokken komen er net voor.
    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    auto* content = new QWidget(scroll);
    blocksLayout = new QVBoxLayout(content);
    blocksLayout->addStretch();
    scroll->setWidget(content);

    auto* topBar = new QHBoxLayout;
    topBar->addWidget(timerLabel);
    topBar->addWidget(volumeLabel);
    topBar->addStretch();
    topBar->addWidget(startButton);
    topBar->addWidget(saveButton);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(topBar);
    layout->addWidget(scroll, 1);
    layout->addWidget(addExerciseButton);

    // Vereiste 52: useful usage of signals/slots
    // Een klik op "+ Oefening toevoegen" opent het zoekvenster en voegt daarna een blok toe.
    connect(addExerciseButton, &QPushButton::clicked, this, &WorkoutWidget::onAddExerciseClicked);
    connect(saveButton, &QPushButton::clicked, this, &WorkoutWidget::onSaveClicked);
    connect(startButton, &QPushButton::clicked, this, &WorkoutWidget::onStartClicked);
    connect(timer, &QTimer::timeout, this, &WorkoutWidget::onTimerTick);
}

void WorkoutWidget::onAddExerciseClicked()
{
    ExerciseSearchDialog dialog(this);

    // exec() geeft Accepted als het venster met accept() is gesloten (door Kies of dubbelklik),
    // en Rejected als de gebruiker het kruisje gebruikt. Alleen bij Accepted komt er een blok bij.
    if (dialog.exec() != QDialog::Accepted)
    {
        return;
    }

    // Cardio krijgt een eigen blok met minuten en afstand, de rest een blok met sets.
    const ExerciseDefinition* chosen = findDefinition(dialog.selectedExercise());
    if (chosen != nullptr && typeOf(chosen->getCategory()) == ExerciseType::Cardio)
    {
        // Op de loopband kun je een helling instellen, dus alleen daar tonen we dat veld.
        const bool treadmill = QString::fromStdString(chosen->getEquipment()).contains("loopband");
        auto* cardio = new CardioBlockWidget(dialog.selectedExercise(), treadmill, this);
        cardioBlocks.push_back(cardio);
        blocksLayout->insertWidget(blocksLayout->count() - 1, cardio);
        return;
    }

    auto* block = new ExerciseBlockWidget(dialog.selectedExercise(), this);
    blocks.push_back(block);
    blocksLayout->insertWidget(blocksLayout->count() - 1, block);
    connect(block, &ExerciseBlockWidget::changed, this, &WorkoutWidget::updateVolume);
    // De rustsignalen van het blok geven we door aan buiten het scherm (hoofdvenster, PSoC).
    connect(block, &ExerciseBlockWidget::restStarted, this, &WorkoutWidget::restStarted);
    connect(block, &ExerciseBlockWidget::restFinished, this, &WorkoutWidget::restFinished);
}

// Vereiste 46: useful usage of nullptr
// Als de naam niet bestaat geven we nullptr terug, en de aanroeper controleert dat.
const ExerciseDefinition* WorkoutWidget::findDefinition(const QString& name) const
{
    for (const ExerciseDefinition& definition : definitions)
    {
        if (QString::fromStdString(definition.getName()) == name)
        {
            return &definition;
        }
    }
    return nullptr;
}

void WorkoutWidget::onSaveClicked()
{
    // Vereiste 40: 2 useful and correct smart pointers
    // De workout wordt gedeeld met de gebruiker (shared_ptr): het scherm en de gebruiker mogen hem
    // allebei vasthouden, en hij verdwijnt pas als niemand hem meer nodig heeft.
    auto workout = std::make_shared<Workout>(QDate::currentDate());

    // Vereiste 6: useful and correct object composition (explain why)
    // Per blok maken we één StrengthExercise met de afgevinkte sets erin. De sets horen bij de
    // oefening (composition) en de oefeningen worden aan de workout toegevoegd (aggregatie).
    for (ExerciseBlockWidget* block : blocks)
    {
        const std::vector<Set> sets = block->completedSets();
        const ExerciseDefinition* found = findDefinition(block->exerciseName());
        if (sets.empty() || found == nullptr)
        {
            continue;   // een blok zonder afgevinkte sets telt niet mee
        }

        auto definition = std::make_shared<const ExerciseDefinition>(*found);
        auto exercise = std::make_shared<StrengthExercise>(definition);
        for (const Set& set : sets)
        {
            exercise->addSet(set);
        }
        workout->addExercise(exercise);
    }

    // Vereiste 5: useful and correct polymorphism (explain why)
    // Een cardioblok wordt een CardioExercise. Workout bewaart hem net als een StrengthExercise als
    // Exercise-pointer, en rekent XP en calorieën met de versie van het echte type.
    for (CardioBlockWidget* cardio : cardioBlocks)
    {
        const ExerciseDefinition* found = findDefinition(cardio->exerciseName());
        if (!cardio->isDone() || found == nullptr)
        {
            continue;   // niet afgevinkt: telt niet mee
        }
        workout->addExercise(cardio->createExercise(std::make_shared<const ExerciseDefinition>(*found)));
    }

    if (workout->getExerciseCount() == 0)
    {
        return;   // lege workout opslaan heeft geen zin
    }

    timer->stop();   // vóór het signaal, zodat het hoofdvenster ziet dat de workout klaar is
    emit workoutSaved(workout);

    // Daarna beginnen we met een lege pagina voor de volgende training.
    for (ExerciseBlockWidget* block : blocks)
    {
        block->deleteLater();
    }
    blocks.clear();
    for (CardioBlockWidget* cardio : cardioBlocks)
    {
        cardio->deleteLater();
    }
    cardioBlocks.clear();
    updateVolume();

    // De timer stopt en begint bij de volgende workout weer op nul.
    timer->stop();
    elapsedSeconds = 0;
    updateTimerLabel();
    startButton->setEnabled(true);
}

bool WorkoutWidget::isRunning() const
{
    return timer->isActive();
}

void WorkoutWidget::onStartClicked()
{
    elapsedSeconds = 0;
    updateTimerLabel();
    timer->start(1000);   // 1000 ms = elke seconde een tik
    startButton->setEnabled(false);
    emit workoutStarted();
}

void WorkoutWidget::onTimerTick()
{
    ++elapsedSeconds;
    updateTimerLabel();
    updateVolume();   // stuurt ook de nieuwe duur door via statsChanged
}

void WorkoutWidget::updateTimerLabel()
{
    timerLabel->setText(QTime(0, 0).addSecs(elapsedSeconds).toString("hh:mm:ss"));
}

void WorkoutWidget::updateVolume()
{
    double volume = 0.0;
    for (const ExerciseBlockWidget* block : blocks)
    {
        volume += block->totalVolume();
    }
    volumeLabel->setText(QString("Volume: %1 kg").arg(volume, 0, 'f', 0));
    emit statsChanged(timerLabel->text(), volume);
}
}