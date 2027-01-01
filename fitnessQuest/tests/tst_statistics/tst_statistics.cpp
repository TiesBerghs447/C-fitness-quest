#include <QtTest>
#include <memory>
#include <vector>
#include "Statistics.h"
#include "Workout.h"
#include "StrengthExercise.h"
#include "CardioExercise.h"
#include "ExerciseDefinition.h"
#include "MuscleGroup.h"
#include "ExerciseDatabase.h"
#include "MuscleAdvice.h"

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
    void bestExercisesAreSortedByActivation();
    void everyMuscleHasAStrengthExercise();
    void setsCountForMusclesByShare();
    void balanceWarnsOnlyWhenLopsided();
    void adviceLinksExercisesToAdd();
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

// De uitleg bij een aangeklikte spier toont de oefeningen die hem het meest gebruiken, beste eerst.
void TstStatistics::bestExercisesAreSortedByActivation()
{
    const auto best = fq::ExerciseDatabase::bestFor(fq::Muscle::MiddleChest, fq::ExerciseType::Strength, 4);
    QCOMPARE(best.size(), std::size_t(4));
    for (std::size_t i = 0; i + 1 < best.size(); ++i)
    {
        QVERIFY(best[i].getMuscleActivation().at(fq::Muscle::MiddleChest)
                >= best[i + 1].getMuscleActivation().at(fq::Muscle::MiddleChest));
        QVERIFY(fq::typeOf(best[i].getCategory()) == fq::ExerciseType::Strength);
    }
}

// Elke spier op de body map moet minstens één krachtoefening als advies kunnen geven.
void TstStatistics::everyMuscleHasAStrengthExercise()
{
    for (const fq::Muscle muscle : fq::AllMuscles)
    {
        QVERIFY2(!fq::ExerciseDatabase::bestFor(muscle, fq::ExerciseType::Strength, 1).empty(), fq::muscleKey(muscle));
    }
}

// 3 sets bankdrukken: 3 sets voor de borst (grootste spier), 1,5 voor de triceps (half zo veel).
void TstStatistics::setsCountForMusclesByShare()
{
    auto def = std::make_shared<fq::ExerciseDefinition>(
        "Bench Press", fq::ExerciseCategory::Chest, false, 0.0, true, "barbell", "test");
    def->addMuscleActivation(fq::Muscle::MiddleChest, 0.6);
    def->addMuscleActivation(fq::Muscle::TricepsLateralHead, 0.3);
    auto exercise = std::make_shared<fq::StrengthExercise>(def);
    for (int i = 0; i < 3; ++i)
    {
        exercise->addSet(fq::Set(80.0, 8));
    }
    fq::Workout workout(QDate(2026, 12, 1));
    workout.addExercise(exercise);

    const auto sets = fq::MuscleAdvice::weightedSets({workout});
    QCOMPARE(sets.at(fq::Muscle::MiddleChest), 3.0);
    QCOMPARE(sets.at(fq::Muscle::TricepsLateralHead), 1.5);
}

// Borst 2x zo veel als rug geeft een waarschuwing, 1,2x niet. Niets getraind: geen waarschuwing.
void TstStatistics::balanceWarnsOnlyWhenLopsided()
{
    QVERIFY(fq::MuscleAdvice::balanceWarnings({}).isEmpty());
    QVERIFY(fq::MuscleAdvice::balanceWarnings({{fq::Muscle::MiddleChest, 12.0}, {fq::Muscle::UpperLats, 10.0}}).isEmpty());

    const QStringList warnings =
        fq::MuscleAdvice::balanceWarnings({{fq::Muscle::MiddleChest, 20.0}, {fq::Muscle::UpperLats, 10.0}});
    QCOMPARE(warnings.size(), 1);
    QVERIFY(warnings.front().contains("borst"));
    QVERIFY(warnings.front().contains("rug"));

    const QStringList missing = fq::MuscleAdvice::balanceWarnings({{fq::Muscle::FrontDeltoid, 5.0}});
    QCOMPARE(missing.size(), 1);
    QVERIFY(missing.front().contains("niet"));
}

// De uitleg heeft een "add:"-link per oefening, zodat de UI hem aan de workout kan toevoegen.
void TstStatistics::adviceLinksExercisesToAdd()
{
    fq::MuscleInfo info;
    info.load = 0.2;
    info.sets = 4.0;
    info.lastTrained = QDate(2026, 12, 30);
    const QString html = fq::MuscleAdvice::html(fq::Muscle::MiddleChest, info, 1.0, QDate(2027, 1, 1));
    QVERIFY(html.contains("weinig getraind"));
    QVERIFY(html.contains("2 dagen geleden"));
    QVERIFY(html.contains("4.0 sets per week"));
    QVERIFY(html.contains("href=\"add:"));
}

QTEST_APPLESS_MAIN(TstStatistics)
#include "tst_statistics.moc"