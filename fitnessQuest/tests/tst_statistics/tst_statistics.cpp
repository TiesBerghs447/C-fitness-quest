#include <QtTest>
#include <memory>
#include <vector>
#include "Statistics.h"
#include "Workout.h"
#include "StrengthExercise.h"
#include "CardioExercise.h"
#include "ExerciseDefinition.h"
#include "MuscleGroup.h"

class TstStatistics : public QObject
{
    Q_OBJECT
private slots:
    void noWorkoutsGivesEmptyResult();
    void loadIsSplitOverMuscleByPercentage();
    void asyncResultEqualsSyncResult();
    void everyMuscleBelongsToTheRightGroup();
    void everyGroupHasARadarAxis();
    void inclineBurnsMoreCaloriesAndGivesMoreXP();
};

void TstStatistics::noWorkoutsGivesEmptyResult()
{
    fq::Statistics stats;
    std::vector<fq::Workout> workouts;
    QVERIFY(stats.calculateMuscleProgress(workouts, 80.0).empty());
}

void TstStatistics::loadIsSplitOverMuscleByPercentage()
{
    auto def = std::make_shared<fq::ExerciseDefinition>(
        "Bench Press", fq::ExerciseCategory::Chest, false, 0.0, true, "barbell", "test");
    def->addMuscleActivation(fq::Muscle::MiddleChest, 0.5);

    auto exercise = std::make_shared<fq::StrengthExercise>(def);
    exercise->addSet(fq::Set(100.0, 10));   // volume 1000, XP 20

    fq::Workout workout(QDate(2026, 12, 1));
    workout.addExercise(exercise);

    std::vector<fq::Workout> workouts;
    workouts.push_back(workout);

    fq::Statistics stats;
    auto result = stats.calculateMuscleProgress(workouts, 80.0);

    QVERIFY(result.size() == 1);
    const fq::MuscleProgress& chest = result.at(fq::Muscle::MiddleChest);
    QCOMPARE(chest.getTotalLoad(), 10.0);   // 20 XP x 0.5
    QCOMPARE(chest.getSetCount(), 1);
    QCOMPARE(chest.getLastTrained(), QDate(2026, 12, 1));
}

// De versie op een aparte thread moet precies hetzelfde uitrekenen als de gewone versie.
void TstStatistics::asyncResultEqualsSyncResult()
{
    auto def = std::make_shared<fq::ExerciseDefinition>(
        "Bench Press", fq::ExerciseCategory::Chest, false, 0.0, true, "barbell", "test");
    def->addMuscleActivation(fq::Muscle::MiddleChest, 0.5);

    auto exercise = std::make_shared<fq::StrengthExercise>(def);
    exercise->addSet(fq::Set(100.0, 10));

    fq::Workout workout(QDate(2026, 12, 1));
    workout.addExercise(exercise);
    std::vector<fq::Workout> workouts{workout};

    fq::Statistics stats;
    auto syncResult = stats.calculateMuscleProgress(workouts, 80.0);
    auto asyncResult = stats.calculateMuscleProgressAsync(workouts, 80.0).get();

    QCOMPARE(asyncResult.size(), syncResult.size());
    QCOMPARE(asyncResult.at(fq::Muscle::MiddleChest).getTotalLoad(),
             syncResult.at(fq::Muscle::MiddleChest).getTotalLoad());
}

// groupOf() moet elke spier bij de juiste spiergroep zetten, anders kloppen de statistieken niet.
void TstStatistics::everyMuscleBelongsToTheRightGroup()
{
    QCOMPARE(fq::groupOf(fq::Muscle::MiddleChest), fq::MuscleGroup::Chest);
    QCOMPARE(fq::groupOf(fq::Muscle::RearDeltoid), fq::MuscleGroup::Shoulders);
    QCOMPARE(fq::groupOf(fq::Muscle::Rhomboids), fq::MuscleGroup::Back);
    QCOMPARE(fq::groupOf(fq::Muscle::Brachioradialis), fq::MuscleGroup::Forearms);
    QCOMPARE(fq::groupOf(fq::Muscle::VastusMedialis), fq::MuscleGroup::Quadriceps);
    QCOMPARE(fq::groupOf(fq::Muscle::TensorFasciaeLatae), fq::MuscleGroup::Abductors);
    QCOMPARE(fq::groupOf(fq::Muscle::NeckExtensors), fq::MuscleGroup::Neck);
}

// De radar op het TFT-scherm heeft zes assen: armen en benen bundelen meerdere groepen.
void TstStatistics::everyGroupHasARadarAxis()
{
    QCOMPARE(fq::radarAxisOf(fq::MuscleGroup::Back), fq::RadarAxis::Back);
    QCOMPARE(fq::radarAxisOf(fq::MuscleGroup::Abs), fq::RadarAxis::Core);
    QCOMPARE(fq::radarAxisOf(fq::MuscleGroup::Neck), fq::RadarAxis::Shoulders);
    QCOMPARE(fq::radarAxisOf(fq::MuscleGroup::Forearms), fq::RadarAxis::Arms);
    QCOMPARE(fq::radarAxisOf(fq::MuscleGroup::Calves), fq::RadarAxis::Legs);
    QCOMPARE(fq::radarAxisOf(fq::MuscleGroup::Abductors), fq::RadarAxis::Legs);
}

// 5 km in 60 minuten wandelen op 10 % helling kost volgens ACSM veel meer dan vlak.
// Snelheid 83.3 m/min: VO2 = 8.33 + 15.0 + 3.5 = 26.8, MET 7.67, x 80 kg x 1 uur = 613 kcal.
void TstStatistics::inclineBurnsMoreCaloriesAndGivesMoreXP()
{
    auto walk = std::make_shared<const fq::ExerciseDefinition>(
        "Incline Walk", fq::ExerciseCategory::Walking, true, 0.4, false, "loopband", "test", 3.5);
    fq::CardioExercise flat(walk, 60, 5.0);
    fq::CardioExercise uphill(walk, 60, 5.0, 0, 10.0);

    QVERIFY(uphill.calculateCalories(80.0) > 2 * flat.calculateCalories(80.0));
    QVERIFY(qAbs(uphill.calculateCalories(80.0) - 613.0) < 2.0);
    QCOMPARE(flat.calculateXP(80.0), 100);
    QCOMPARE(uphill.calculateXP(80.0), 200);
}

QTEST_APPLESS_MAIN(TstStatistics)
#include "tst_statistics.moc"