#include <QtTest>
#include <memory>
#include <vector>
#include "Statistics.h"
#include "Workout.h"
#include "StrengthExercise.h"
#include "ExerciseDefinition.h"

class TstStatistics : public QObject
{
    Q_OBJECT
private slots:
    void noWorkoutsGivesEmptyResult();
    void loadIsSplitOverMuscleByPercentage();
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

QTEST_APPLESS_MAIN(TstStatistics)
#include "tst_statistics.moc"