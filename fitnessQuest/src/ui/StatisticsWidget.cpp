#include "StatisticsWidget.h"
#include "User.h"
#include "Statistics.h"
#include "MuscleGroup.h"
#include "StrengthExercise.h"

#include <QComboBox>
#include <QHeaderView>
#include <QLabel>
#include <QProgressBar>
#include <QTableWidget>
#include <QVBoxLayout>
#include <algorithm>
#include <map>

namespace fq
{
StatisticsWidget::StatisticsWidget(QWidget* parent)
    : QWidget(parent)
{
    periodCombo = new QComboBox(this);
    periodCombo->addItem("Laatste 7 dagen", 7);
    periodCombo->addItem("Laatste 30 dagen", 30);
    periodCombo->addItem("Alles", -1);
    periodCombo->setCurrentIndex(1);

    totalsLabel = new QLabel(this);

    table = new QTableWidget(0, 3, this);
    table->setHorizontalHeaderLabels({"Spiergroep", "Belasting", "Laatst getraind"});
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(periodCombo);
    layout->addWidget(totalsLabel);
    layout->addWidget(table);

    // Vereiste 52: useful usage of signals/slots
    // Een andere periode kiezen rekent de statistieken meteen opnieuw uit.
    connect(periodCombo, &QComboBox::currentIndexChanged, this, &StatisticsWidget::refresh);
}

void StatisticsWidget::showUser(const User& user)
{
    bodyWeightKg = user.getWeight();
    workouts.clear();
    for (const auto& workout : user.getWorkouts())
    {
        workouts.push_back(*workout);
    }
    refresh();
}

void StatisticsWidget::refresh()
{
    // Alleen de workouts uit de gekozen periode
    const int days = periodCombo->currentData().toInt();
    const QDate from = QDate::currentDate().addDays(-days + 1);
    std::vector<Workout> selected;
    for (const Workout& workout : workouts)
    {
        if (days == -1 || workout.getDate() >= from)
        {
            selected.push_back(workout);
        }
    }

    // Totalen
    int sets = 0;
    double volume = 0.0;
    double calories = 0.0;
    for (const Workout& workout : selected)
    {
        calories += workout.getTotalCalories(bodyWeightKg);
        for (const auto& exercise : workout.getExercises())
        {
            if (const auto strength = std::dynamic_pointer_cast<StrengthExercise>(exercise))
            {
                sets += static_cast<int>(strength->getSets().size());
                volume += strength->getTotalVolume(bodyWeightKg);
            }
        }
    }
    totalsLabel->setText(QString("%1 workouts, %2 sets, %3 kg getild, %4 kcal")
                             .arg(static_cast<int>(selected.size()))
                             .arg(sets)
                             .arg(volume, 0, 'f', 0)
                             .arg(calories, 0, 'f', 0));

    // Vereiste 50: useful usage of threads
    // De spierbelasting wordt op een aparte thread uitgerekend (Statistics gebruikt std::async).
    // .get() wacht tot de thread klaar is en geeft dan het resultaat.
    const Statistics stats;
    const std::map<Muscle, MuscleProgress> perMuscle =
        stats.calculateMuscleProgressAsync(selected, bodyWeightKg).get();

    // Vereiste 45: useful container class
    // De losse spieren worden per spiergroep opgeteld in een map: elke groep staat er één keer in.
    struct GroupTotal
    {
        double load = 0.0;
        QDate lastTrained;
    };
    std::map<MuscleGroup, GroupTotal> perGroup;
    for (const auto& [muscle, progress] : perMuscle)
    {
        GroupTotal& total = perGroup[groupOf(muscle)];
        total.load += progress.getTotalLoad();
        total.lastTrained = std::max(total.lastTrained, progress.getLastTrained());
    }

    double maxLoad = 0.0;
    for (const auto& [group, total] : perGroup)
    {
        maxLoad = std::max(maxLoad, total.load);
    }

    // Alle spiergroepen tonen, ook de nooit getrainde: die wil je juist zien.
    table->setRowCount(0);
    for (int g = static_cast<int>(MuscleGroup::Chest); g <= static_cast<int>(MuscleGroup::Neck); ++g)
    {
        const auto group = static_cast<MuscleGroup>(g);
        const GroupTotal total = perGroup.count(group) ? perGroup[group] : GroupTotal();

        const int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(groupName(group)));

        // Vereiste 41: dynamic memory allocation (new)
        // De balk wordt met new gemaakt; de tabel wordt eigenaar en ruimt hem op bij de volgende refresh.
        auto* bar = new QProgressBar;
        bar->setRange(0, 100);
        bar->setValue(maxLoad > 0.0 ? static_cast<int>(100.0 * total.load / maxLoad) : 0);
        bar->setFormat(QString::number(total.load, 'f', 0));
        table->setCellWidget(row, 1, bar);

        const QString last = total.lastTrained.isValid()
                                 ? QLocale().toString(total.lastTrained, "d MMM yyyy")
                                 : QString("nooit");
        table->setItem(row, 2, new QTableWidgetItem(last));
    }
    table->resizeColumnToContents(0);
    table->resizeColumnToContents(2);
}
}
