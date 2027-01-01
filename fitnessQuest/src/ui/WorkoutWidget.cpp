#include "WorkoutWidget.h"
#include "ExerciseBlockWidget.h"
#include "CardioBlockWidget.h"
#include "CardioExercise.h"
#include "BodyMapPanel.h"
#include "BodyMapWidget.h"
#include "ExerciseDatabase.h"
#include "ExerciseSearchDialog.h"

#include <algorithm>

#include <QComboBox>
#include <QDate>
#include <QInputDialog>
#include <QMessageBox>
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
    auto* discardButton = new QPushButton("Workout verwijderen", this);
    presetCombo = new QComboBox(this);
    presetCombo->setMinimumWidth(160);
    loadPresetButton = new QPushButton("Preset laden", this);
    savePresetButton = new QPushButton("Opslaan als preset", this);
    removePresetButton = new QPushButton("Preset verwijderen", this);
    timer = new QTimer(this);

    // De blokken staan in een scrollgebied, zodat er genoeg oefeningen passen.
    // De stretch onderaan duwt de blokken naar boven; nieuwe blokken komen er net voor.
    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    auto* content = new QWidget(scroll);
    blocksLayout = new QVBoxLayout(content);
    blocksLayout->addStretch();
    scroll->setWidget(content);

    // Naast de blokken een 3D-lichaam dat live kleurt met de spieren van de afgevinkte sets.
    auto* bodyPanel = new BodyMapPanel(this);
    bodyPanel->setTitle("Getraind in deze workout:");
    bodyPanel->setShowBalance(false);   // één workout is altijd scheef (bv. een borstdag)
    bodyMap = bodyPanel->map();
    auto* workRow = new QHBoxLayout;
    workRow->addWidget(scroll, 3);
    workRow->addWidget(bodyPanel, 2);

    auto* topBar = new QHBoxLayout;
    topBar->addWidget(timerLabel);
    topBar->addWidget(volumeLabel);
    topBar->addStretch();
    topBar->addWidget(startButton);
    topBar->addWidget(saveButton);
    topBar->addWidget(discardButton);

    // Presets: een opgeslagen lijst oefeningen in één klik als blokken neerzetten
    auto* presetBar = new QHBoxLayout;
    presetBar->addWidget(new QLabel("Preset:", this));
    presetBar->addWidget(presetCombo);
    presetBar->addWidget(loadPresetButton);
    presetBar->addStretch();
    presetBar->addWidget(savePresetButton);
    presetBar->addWidget(removePresetButton);
    setPresets({});

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(topBar);
    layout->addLayout(presetBar);
    layout->addLayout(workRow, 1);
    layout->addWidget(addExerciseButton);

    // Vereiste 52: useful usage of signals/slots
    // Een klik op "+ Oefening toevoegen" opent het zoekvenster en voegt daarna een blok toe.
    connect(addExerciseButton, &QPushButton::clicked, this, &WorkoutWidget::onAddExerciseClicked);
    connect(saveButton, &QPushButton::clicked, this, &WorkoutWidget::onSaveClicked);
    connect(startButton, &QPushButton::clicked, this, &WorkoutWidget::onStartClicked);
    connect(discardButton, &QPushButton::clicked, this, &WorkoutWidget::onDiscardClicked);
    connect(timer, &QTimer::timeout, this, &WorkoutWidget::onTimerTick);
    connect(loadPresetButton, &QPushButton::clicked, this, &WorkoutWidget::onLoadPresetClicked);
    connect(savePresetButton, &QPushButton::clicked, this, &WorkoutWidget::onSavePresetClicked);
    connect(removePresetButton, &QPushButton::clicked, this, &WorkoutWidget::onRemovePresetClicked);
    connect(bodyPanel, &BodyMapPanel::addExerciseRequested, this, &WorkoutWidget::addExercise);
    connect(bodyPanel, &BodyMapPanel::muscleShown, this, &WorkoutWidget::muscleShown);
}

void WorkoutWidget::addExercise(const QString& name)
{
    addBlock(name);
}

void WorkoutWidget::setBodyWeight(double kg)
{
    bodyWeightKg = kg;
}

void WorkoutWidget::setPresets(const std::vector<WorkoutPreset>& newPresets)
{
    presets = newPresets;
    presetCombo->clear();
    for (const WorkoutPreset& preset : presets)
    {
        presetCombo->addItem(QString::fromStdString(preset.getName()));
    }
    const bool any = !presets.empty();
    presetCombo->setEnabled(any);
    loadPresetButton->setEnabled(any);
    removePresetButton->setEnabled(any);
}

// De oefeningen van de gekozen preset komen als lege blokken onder de blokken die er al staan.
void WorkoutWidget::onLoadPresetClicked()
{
    const int index = presetCombo->currentIndex();
    if (index < 0 || index >= static_cast<int>(presets.size()))
    {
        return;
    }
    for (const WorkoutPreset::Item& item : presets[index].getItems())
    {
        addBlock(QString::fromStdString(item.exercise), item.sets);
    }
}

// De oefeningen die nu op het scherm staan, in dezelfde volgorde en met hun aantal sets, worden een preset.
void WorkoutWidget::onSavePresetClicked()
{
    std::vector<WorkoutPreset::Item> names;
    for (int i = 0; i < blocksLayout->count(); ++i)
    {
        QWidget* widget = blocksLayout->itemAt(i)->widget();
        if (auto* block = qobject_cast<ExerciseBlockWidget*>(widget))
        {
            names.push_back({block->exerciseName().toStdString(), block->setCount()});
        }
        else if (auto* cardio = qobject_cast<CardioBlockWidget*>(widget))
        {
            names.push_back({cardio->exerciseName().toStdString(), 1});
        }
    }
    if (names.empty())
    {
        QMessageBox::information(this, "Preset", "Voeg eerst oefeningen toe, dan kun je ze als preset opslaan.");
        return;
    }

    bool ok = false;
    const QString name = QInputDialog::getText(this, "Preset opslaan", "Naam van de preset (bv. Push):",
                                               QLineEdit::Normal, presetCombo->currentText(), &ok).trimmed();
    if (!ok || name.isEmpty())
    {
        return;
    }
    emit presetSaved(WorkoutPreset(name.toStdString(), names));
}

void WorkoutWidget::onRemovePresetClicked()
{
    const QString name = presetCombo->currentText();
    if (name.isEmpty())
    {
        return;
    }
    if (QMessageBox::question(this, "Preset verwijderen", QString("Preset \"%1\" verwijderen?").arg(name))
        == QMessageBox::Yes)
    {
        emit presetRemoved(name);
    }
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

    for (const QString& name : dialog.selectedExercises())
    {
        addBlock(name);
    }
}

void WorkoutWidget::addBlock(const QString& name, int sets)
{
    // Cardio krijgt een eigen blok met minuten en afstand, de rest een blok met sets.
    const ExerciseDefinition* chosen = findDefinition(name);
    if (chosen != nullptr && typeOf(chosen->getCategory()) == ExerciseType::Cardio)
    {
        // Op de loopband kun je een helling instellen, dus alleen daar tonen we dat veld.
        const bool treadmill = QString::fromStdString(chosen->getEquipment()).contains("loopband");
        auto* cardio = new CardioBlockWidget(name, treadmill, this);
        cardioBlocks.push_back(cardio);
        blocksLayout->insertWidget(blocksLayout->count() - 1, cardio);
        connect(cardio, &CardioBlockWidget::changed, this, &WorkoutWidget::updateVolume);
        connect(cardio, &CardioBlockWidget::removeRequested, this,
                [this, cardio] { removeBlock(cardio, cardio->isDone()); });
        return;
    }

    auto* block = new ExerciseBlockWidget(name, sets, this);
    blocks.push_back(block);
    blocksLayout->insertWidget(blocksLayout->count() - 1, block);
    connect(block, &ExerciseBlockWidget::changed, this, &WorkoutWidget::updateVolume);
    connect(block, &ExerciseBlockWidget::removeRequested, this,
            [this, block] { removeBlock(block, !block->completedSets().empty()); });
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

// Maakt van de blokken op het scherm een Workout met alleen de afgevinkte sets en cardio.
// Wordt gebruikt bij opslaan en om de body map live te kleuren.
std::shared_ptr<Workout> WorkoutWidget::buildWorkout() const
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
    return workout;
}

void WorkoutWidget::onSaveClicked()
{
    const std::shared_ptr<Workout> workout = buildWorkout();
    if (workout->getExerciseCount() == 0)
    {
        return;   // lege workout opslaan heeft geen zin
    }

    timer->stop();   // vóór het signaal, zodat het hoofdvenster ziet dat de workout klaar is
    emit workoutSaved(workout);

    // Daarna beginnen we met een lege pagina voor de volgende training.
    clearWorkout();
}

void WorkoutWidget::clearWorkout()
{
    // hide en removeWidget meteen, deleteLater pas daarna: we kunnen midden in een klik van zo'n blok zitten
    for (ExerciseBlockWidget* block : blocks)
    {
        block->hide();
        blocksLayout->removeWidget(block);
        block->deleteLater();
    }
    blocks.clear();
    for (CardioBlockWidget* cardio : cardioBlocks)
    {
        cardio->hide();
        blocksLayout->removeWidget(cardio);
        cardio->deleteLater();
    }
    cardioBlocks.clear();

    // De timer stopt en begint bij de volgende workout weer op nul.
    timer->stop();
    elapsedSeconds = 0;
    updateTimerLabel();
    startButton->setEnabled(true);
    updateVolume();
}

void WorkoutWidget::onDiscardClicked()
{
    if (blocks.empty() && cardioBlocks.empty() && !timer->isActive())
    {
        return;   // er is niets om weg te gooien
    }
    if (QMessageBox::question(this, "Workout verwijderen",
                              "Deze workout is nog niet opgeslagen. Toch verwijderen?",
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
    {
        return;
    }
    clearWorkout();
    emit workoutDiscarded();
}

void WorkoutWidget::removeBlock(QWidget* block, bool hasDoneWork)
{
    if (hasDoneWork
        && QMessageBox::question(this, "Oefening verwijderen",
                                 "Je hebt hier al iets afgevinkt. Toch verwijderen?",
                                 QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
    {
        return;
    }
    blocks.erase(std::remove(blocks.begin(), blocks.end(), block), blocks.end());
    cardioBlocks.erase(std::remove(cardioBlocks.begin(), cardioBlocks.end(), block), cardioBlocks.end());
    block->hide();
    blocksLayout->removeWidget(block);
    block->deleteLater();
    updateVolume();
}

bool WorkoutWidget::isRunning() const
{
    return timer->isActive();
}

void WorkoutWidget::onStartClicked()
{
    // Staan er nog geen oefeningen en heb je presets, dan kies je bij het starten meteen
    // een preset of een lege workout.
    if (!presets.empty() && blocks.empty() && cardioBlocks.empty())
    {
        QStringList choices{"Lege workout"};
        for (const WorkoutPreset& preset : presets)
        {
            choices << QString::fromStdString(preset.getName());
        }
        bool ok = false;
        const QString choice = QInputDialog::getItem(this, "Workout starten", "Kies een preset:",
                                                     choices, 0, false, &ok);
        if (!ok)
        {
            return;   // geannuleerd: de workout start niet
        }
        const int index = choices.indexOf(choice) - 1;   // -1 = lege workout
        if (index >= 0)
        {
            for (const WorkoutPreset::Item& item : presets[index].getItems())
            {
                addBlock(QString::fromStdString(item.exercise), item.sets);
            }
        }
    }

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
    bodyMap->showWorkouts({*buildWorkout()}, bodyWeightKg);
    emit statsChanged(timerLabel->text(), volume);
}
}