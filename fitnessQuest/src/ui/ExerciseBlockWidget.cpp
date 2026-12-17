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

namespace fq
{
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

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(title);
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

int ExerciseBlockWidget::setCount() const
{
    return static_cast<int>(rows.size());
}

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

QString ExerciseBlockWidget::exerciseName() const
{
    return name;
}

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