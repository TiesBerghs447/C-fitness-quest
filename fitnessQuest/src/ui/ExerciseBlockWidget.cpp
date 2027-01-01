#include "ExerciseBlockWidget.h"

#include <algorithm>

#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QTimer>

// Vereiste 14: maintainability by clean uniform code style and good function naming and/or comments everywhere
// Elke klasse volgt dezelfde stijl: PascalCase voor klassen, camelCase voor functies en variabelen,
// een eigen .h/.cpp-paar en een korte uitleg boven elke functie over wat ze doet en waarom.

// Eén blok op het workoutscherm voor één krachtoefening (zoals in de Heavy-app): een rij per set met
// gewicht, herhalingen, RPE en een vinkje, plus een eigen rusttimer die start zodra je een set afvinkt.
namespace fq
{
// Bouwt de titel, de rustinstelling (standaard 90 s), de lijst met sets en de knop "+ set".
// startSets komt uit een preset: zo krijgt het blok meteen evenveel sets als de vorige keer.
ExerciseBlockWidget::ExerciseBlockWidget(const QString& exerciseName, int startSets, QWidget* parent)
    : QWidget(parent), name(exerciseName)
{
    auto* title = new QLabel(exerciseName, this);
    rowsLayout = new QVBoxLayout;
    auto* addSetButton = new QPushButton("+ set", this);

    restEdit = new QSpinBox(this);
    restEdit->setRange(10, 600);
    restEdit->setValue(90);
    restEdit->setSuffix(" s rust");
    restLabel = new QLabel("Rust: -", this);
    restTimer = new QTimer(this);

    auto* restRow = new QHBoxLayout;
    restRow->addWidget(restEdit);
    restRow->addWidget(restLabel);
    restRow->addStretch();

    auto* removeButton = new QPushButton("Verwijderen", this);
    auto* titleRow = new QHBoxLayout;
    titleRow->addWidget(title);
    titleRow->addStretch();
    titleRow->addWidget(removeButton);
    connect(removeButton, &QPushButton::clicked, this, &ExerciseBlockWidget::removeRequested);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(titleRow);
    layout->addLayout(restRow);
    layout->addLayout(rowsLayout);
    layout->addWidget(addSetButton);

    connect(addSetButton, &QPushButton::clicked, this, &ExerciseBlockWidget::addSetRow);
    connect(restTimer, &QTimer::timeout, this, &ExerciseBlockWidget::onRestTick);

    // Minstens één set, anders is er niets om in te vullen
    for (int i = 0; i < std::max(1, startSets); ++i)
    {
        addSetRow();
    }
}

// Aantal sets in dit blok, ook de niet afgevinkte. Nodig om een preset met het juiste aantal sets op te slaan.
int ExerciseBlockWidget::setCount() const
{
    return static_cast<int>(rows.size());
}

// Voegt onderaan een nieuwe setrij toe. De rij neemt de waarden van de vorige set over, en het vinkje
// start de rusttimer en laat via restStarted het PSoC-bord meetellen.
void ExerciseBlockWidget::addSetRow()
{
    SetRow row;
    row.container = new QWidget(this);
    auto* rowLayout = new QHBoxLayout(row.container);

    auto* numberLabel = new QLabel(QString("Set %1").arg(rows.size() + 1), row.container);

    row.weight = new QDoubleSpinBox(row.container);
    row.weight->setRange(0.0, 500.0);
    row.weight->setSuffix(" kg");
    row.weight->setSingleStep(2.5);

    row.reps = new QSpinBox(row.container);
    row.reps->setRange(1, 100);
    row.reps->setValue(10);

    row.rpe = new QSpinBox(row.container);
    row.rpe->setRange(0, 10);

    row.done = new QCheckBox(row.container);

    // Een nieuwe set begint met de waarden van de vorige set, dat scheelt typen.
    if (!rows.empty())
    {
        row.weight->setValue(rows.back().weight->value());
        row.reps->setValue(rows.back().reps->value());
        row.rpe->setValue(rows.back().rpe->value());
    }

    rowLayout->addWidget(numberLabel);
    rowLayout->addWidget(row.weight);
    rowLayout->addWidget(row.reps);
    rowLayout->addWidget(row.rpe);
    rowLayout->addWidget(row.done);
    rowsLayout->addWidget(row.container);

    // Elke wijziging in een rij wordt doorgegeven met het ene signal changed().
    connect(row.weight, &QDoubleSpinBox::valueChanged, this, &ExerciseBlockWidget::changed);
    connect(row.reps, &QSpinBox::valueChanged, this, &ExerciseBlockWidget::changed);
    connect(row.done, &QCheckBox::toggled, this, [this](bool checked) {
        emit changed();
        if (checked)
        {
            restRemaining = restEdit->value();
            restLabel->setText(QString("Rust: %1 s").arg(restRemaining));
            restTimer->start(1000);
            emit restStarted(restRemaining);
        }
    });
    rows.push_back(row);
    emit changed();
}

// Naam van de oefening, om bij het opslaan de juiste ExerciseDefinition op te zoeken.
QString ExerciseBlockWidget::exerciseName() const
{
    return name;
}

// Alleen de afgevinkte sets worden opgeslagen: een set die je niet gedaan hebt telt niet mee.
std::vector<Set> ExerciseBlockWidget::completedSets() const
{
    std::vector<Set> result;
    for (const SetRow& row : rows)
    {
        if (row.done->isChecked())
        {
            result.push_back(Set(row.weight->value(),
                                 static_cast<std::uint8_t>(row.reps->value()),
                                 static_cast<std::uint8_t>(row.rpe->value())));
        }
    }
    return result;
}

// Volume (gewicht x herhalingen) van de afgevinkte sets, voor de live teller bovenaan het workoutscherm.
double ExerciseBlockWidget::totalVolume() const
{
    double volume = 0.0;
    for (const SetRow& row : rows)
    {
        if (row.done->isChecked())
        {
            volume += row.weight->value() * row.reps->value();
        }
    }
    return volume;
}

// Wordt elke seconde aangeroepen door restTimer. Telt af, stuurt de resterende tijd door naar het bord
// (restTick) en meldt restFinished wanneer de rust voorbij is.
void ExerciseBlockWidget::onRestTick()
{
    --restRemaining;
    restLabel->setText(QString("Rust: %1 s").arg(restRemaining));
    emit restTick(restRemaining);

    if (restRemaining <= 0)
    {
        restTimer->stop();
        restLabel->setText("Rust: klaar");
        emit restFinished();
    }
}
}