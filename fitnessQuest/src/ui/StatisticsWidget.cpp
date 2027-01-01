#include "StatisticsWidget.h"
#include "User.h"
#include "Statistics.h"
#include "MuscleGroup.h"
#include "StrengthExercise.h"
#include "ProgressPredictor.h"
#include "BodyMapPanel.h"
#include "BodyMapWidget.h"

#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QPushButton>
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

    trendLabel = new QLabel(this);
    trendTable = new QTableWidget(0, 4, this);
    trendTable->setHorizontalHeaderLabels({"Oefening", "Geschatte 1RM nu", "Per week", "Over 4 weken"});
    trendTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    trendTable->verticalHeader()->hide();
    trendTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    trendTable->setSelectionMode(QAbstractItemView::NoSelection);

    // Naast de tabel het 3D-lichaam met knoppen en uitleg over de aangeklikte spier.
    auto* bodyPanel = new BodyMapPanel(this);
    bodyPanel->setTitle("Deze periode:");
    bodyMap = bodyPanel->map();
    // Vergelijken: een tweede lichaam met de vorige periode, met dezelfde kleurschaal.
    previousPanel = new BodyMapPanel(this);
    previousPanel->setTitle("Vorige periode:");
    previousPanel->hide();
    compareBox = new QCheckBox("Vergelijk met de vorige periode", this);
    auto* tableRow = new QHBoxLayout;
    tableRow->addWidget(table, 3);
    tableRow->addWidget(bodyPanel, 2);
    tableRow->addWidget(previousPanel, 2);

    auto* layout = new QVBoxLayout(this);
    auto* topRow = new QHBoxLayout;
    topRow->addWidget(periodCombo, 1);
    topRow->addWidget(compareBox);
    layout->addLayout(topRow);
    layout->addWidget(totalsLabel);
    layout->addLayout(tableRow, 3);
    layout->addWidget(trendLabel);
    layout->addWidget(trendTable, 2);

    // Vereiste 52: useful usage of signals/slots
    // Een andere periode kiezen rekent de statistieken meteen opnieuw uit.
    connect(periodCombo, &QComboBox::currentIndexChanged, this, &StatisticsWidget::refresh);
    connect(compareBox, &QCheckBox::toggled, this, &StatisticsWidget::refresh);
    for (BodyMapPanel* panel : {bodyPanel, previousPanel})
    {
        connect(panel, &BodyMapPanel::addExerciseRequested, this, &StatisticsWidget::addExerciseRequested);
        connect(panel, &BodyMapPanel::muscleShown, this, &StatisticsWidget::muscleShown);
    }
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
    showTrends(user);
}

// De trend kijkt altijd naar alle workouts, los van de gekozen periode: een lijn door
// 7 dagen data zegt weinig.
void StatisticsWidget::showTrends(const User& user)
{
    const std::vector<StrengthTrend> trends = ProgressPredictor::predict(user);

    trendTable->setRowCount(0);
    for (const StrengthTrend& trend : trends)
    {
        const int row = trendTable->rowCount();
        trendTable->insertRow(row);
        trendTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(trend.exercise)));
        trendTable->setItem(row, 1, new QTableWidgetItem(QString("%1 kg").arg(trend.current1RM, 0, 'f', 1)));
        trendTable->setItem(row, 2, new QTableWidgetItem(QString("%1%2 kg")
                                                             .arg(trend.kgPerWeek >= 0 ? "+" : "")
                                                             .arg(trend.kgPerWeek, 0, 'f', 1)));
        trendTable->setItem(row, 3, new QTableWidgetItem(QString("%1 kg").arg(trend.predicted1RM, 0, 'f', 1)));
    }

    for (int column = 1; column < 4; ++column)
    {
        trendTable->resizeColumnToContents(column);
    }

    trendLabel->setText(trends.empty()
                            ? QString("Krachttrend: train een oefening op minstens 3 dagen om een voorspelling te zien.")
                            : QString("Krachttrend (lineaire regressie op je beste set per dag):"));
}

void StatisticsWidget::refresh()
{
    // Alleen de workouts uit de gekozen periode
    const int days = periodCombo->currentData().toInt();
    const QDate from = QDate::currentDate().addDays(-days + 1);
    std::vector<Workout> selected;
    std::vector<Workout> previous;   // de periode net daarvoor, even lang (leeg bij "Alles")
    for (const Workout& workout : workouts)
    {
        if (days == -1 || workout.getDate() >= from)
        {
            selected.push_back(workout);
        }
        else if (workout.getDate() >= from.addDays(-days))
        {
            previous.push_back(workout);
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

    // Het 3D-lichaam kleurt elke losse spier die in deze periode getraind is. Bij vergelijken
    // krijgen beide lichamen dezelfde schaal, anders is rood links iets anders dan rood rechts.
    const bool compare = compareBox->isChecked() && days != -1;
    compareBox->setEnabled(days != -1);
    previousPanel->setVisible(compare);
    if (compare)
    {
        const double scale = std::max(BodyMapWidget::maxMuscleLoad(selected, bodyWeightKg),
                                      BodyMapWidget::maxMuscleLoad(previous, bodyWeightKg));
        bodyMap->showWorkouts(selected, bodyWeightKg, days, scale);
        previousPanel->map()->showWorkouts(previous, bodyWeightKg, days, scale);
    }
    else
    {
        bodyMap->showWorkouts(selected, bodyWeightKg, days);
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

    updateRadar(selected, previous);
}

int StatisticsWidget::getPeriodDays() const
{
    const int days = periodCombo->currentData().toInt();
    return days == -1 ? 0 : days;
}

// Belasting per radaras voor deze en de vorige periode. Beide worden geschaald op hetzelfde
// maximum, zodat je op het TFT-scherm ziet of je meer of minder deed dan de vorige periode.
void StatisticsWidget::updateRadar(const std::vector<Workout>& current, const std::vector<Workout>& previous)
{
    const Statistics stats;
    // Vereiste 49: useful usage of a lambda function
    // Dezelfde berekening voor twee periodes: de lambda telt de spieren op per radaras.
    auto loadPerAxis = [&](const std::vector<Workout>& period) {
        std::array<double, RadarAxisCount> load{};
        for (const auto& [muscle, progress] : stats.calculateMuscleProgress(period, bodyWeightKg))
        {
            load[static_cast<int>(radarAxisOf(groupOf(muscle)))] += progress.getTotalLoad();
        }
        return load;
    };

    const auto now = loadPerAxis(current);
    const auto before = loadPerAxis(previous);
    const double maxLoad = std::max(*std::max_element(now.begin(), now.end()),
                                    *std::max_element(before.begin(), before.end()));

    for (int axis = 0; axis < RadarAxisCount; ++axis)
    {
        radarCurrent[axis] = maxLoad > 0.0 ? static_cast<int>(100.0 * now[axis] / maxLoad + 0.5) : 0;
        radarPrevious[axis] = maxLoad > 0.0 ? static_cast<int>(100.0 * before[axis] / maxLoad + 0.5) : 0;
    }
    emit radarChanged();
}
}
