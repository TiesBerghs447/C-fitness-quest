#include "CardioBlockWidget.h"
#include "CardioExercise.h"
#include "ExerciseDefinition.h"

#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

namespace fq
{
// Blok voor één cardio-oefening: minuten, afstand (optioneel), hartslag (optioneel) en een vinkje.
// Het hellingsveld staat alleen aan bij oefeningen op een loopband (showIncline), want alleen daar telt het.
CardioBlockWidget::CardioBlockWidget(const QString& exerciseName, bool showIncline, QWidget* parent)
    : QWidget(parent), name(exerciseName)
{
    auto* title = new QLabel(exerciseName, this);

    minutesEdit = new QSpinBox(this);
    minutesEdit->setRange(1, 600);
    minutesEdit->setValue(30);
    minutesEdit->setSuffix(" min");

    distanceEdit = new QDoubleSpinBox(this);
    distanceEdit->setRange(0.0, 300.0);
    distanceEdit->setDecimals(2);
    distanceEdit->setSingleStep(0.5);
    distanceEdit->setSuffix(" km");
    distanceEdit->setSpecialValueText("geen afstand");   // 0 = niet ingevuld (bv. roeien op tijd)

    heartRateEdit = new QSpinBox(this);
    heartRateEdit->setRange(0, 230);
    heartRateEdit->setSuffix(" bpm");
    heartRateEdit->setSpecialValueText("hartslag onbekend");

    inclineEdit = new QDoubleSpinBox(this);
    inclineEdit->setRange(0.0, 15.0);   // de meeste loopbanden gaan tot 15 procent
    inclineEdit->setDecimals(1);
    inclineEdit->setSingleStep(0.5);
    inclineEdit->setPrefix("Helling ");
    inclineEdit->setSuffix(" %");
    inclineEdit->setVisible(showIncline);

    doneBox = new QCheckBox("Klaar", this);

    auto* row = new QHBoxLayout;
    row->addWidget(minutesEdit);
    row->addWidget(distanceEdit);
    row->addWidget(heartRateEdit);
    row->addWidget(inclineEdit);
    row->addWidget(doneBox);
    row->addStretch();

    auto* removeButton = new QPushButton("Verwijderen", this);
    auto* titleRow = new QHBoxLayout;
    titleRow->addWidget(title);
    titleRow->addStretch();
    titleRow->addWidget(removeButton);
    connect(removeButton, &QPushButton::clicked, this, &CardioBlockWidget::removeRequested);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(titleRow);
    layout->addLayout(row);

    // Vereiste 52: useful usage of signals/slots
    // Elke wijziging (signal-naar-signal) laat het workoutscherm weten dat het moet verversen.
    connect(doneBox, &QCheckBox::toggled, this, &CardioBlockWidget::changed);
    connect(minutesEdit, &QSpinBox::valueChanged, this, &CardioBlockWidget::changed);
    connect(distanceEdit, &QDoubleSpinBox::valueChanged, this, &CardioBlockWidget::changed);
}

// Naam van de oefening, om bij het opslaan de juiste ExerciseDefinition op te zoeken.
QString CardioBlockWidget::exerciseName() const
{
    return name;
}

// Het blok telt alleen mee als het afgevinkt is en er minstens één minuut is ingevuld.
bool CardioBlockWidget::isDone() const
{
    return doneBox->isChecked() && minutesEdit->value() > 0;
}

// Maakt van de ingevulde velden een CardioExercise die in de workout komt. Calorieën en XP rekent
// CardioExercise zelf uit, met de afstand en de helling als die ingevuld zijn.
std::shared_ptr<CardioExercise> CardioBlockWidget::createExercise(std::shared_ptr<const ExerciseDefinition> definition) const
{
    return std::make_shared<CardioExercise>(definition,
                                            minutesEdit->value(),
                                            distanceEdit->value(),
                                            static_cast<std::uint8_t>(heartRateEdit->value()),
                                            inclineEdit->value());
}
}
