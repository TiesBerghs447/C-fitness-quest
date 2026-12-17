#include <QtTest>
#include <memory>

#include "ProgressPredictor.h"
#include "User.h"
#include "Workout.h"
#include "StrengthExercise.h"
#include "ExerciseDefinition.h"
#include "Set.h"

// Vereiste 53: test-driven development (= written test plan or unit tests)
// Test de lineaire regressie van ProgressPredictor (met Eigen) en de voorspelling per oefening.
class TstProgressPredictor : public QObject
{
    Q_OBJECT
private slots:
    void perfectLineIsFoundExactly();
    void noisyPointsGiveLeastSquaresLine();
    void sameDayOnlyGivesFlatLine();
    void predictsFutureOneRepMax();
    void needsAtLeastThreeTrainingDays();
};

void TstProgressPredictor::perfectLineIsFoundExactly()
{
    const fq::LinearFit fit = fq::ProgressPredictor::fitLine({{0, 100}, {7, 101}, {14, 102}});
    QVERIFY(qAbs(fit.intercept - 100.0) < 1e-9);
    QVERIFY(qAbs(fit.slope - 1.0 / 7.0) < 1e-9);
}

// Punten (0,1), (1,3), (2,2): de kleinste-kwadratenlijn is y = 1.5 + 0.5x
void TstProgressPredictor::noisyPointsGiveLeastSquaresLine()
{
    const fq::LinearFit fit = fq::ProgressPredictor::fitLine({{0, 1}, {1, 3}, {2, 2}});
    QVERIFY(qAbs(fit.intercept - 1.5) < 1e-9);
    QVERIFY(qAbs(fit.slope - 0.5) < 1e-9);
}

void TstProgressPredictor::sameDayOnlyGivesFlatLine()
{
    const fq::LinearFit fit = fq::ProgressPredictor::fitLine({{3, 90}, {3, 110}});
    QCOMPARE(fit.slope, 0.0);
    QCOMPARE(fit.intercept, 100.0);
}

// Elke week 3 kg zwaarder bij 1 rep: de 1RM (Epley, x 31/30) stijgt elke week 3.1 kg
void TstProgressPredictor::predictsFutureOneRepMax()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    auto bench = std::make_shared<const fq::ExerciseDefinition>(
        "Bench Press", fq::ExerciseCategory::Chest, false, 0.0, true, "barbell", "test");
    for (int week = 0; week < 4; ++week)
    {
        auto exercise = std::make_shared<fq::StrengthExercise>(bench);
        exercise->addSet(fq::Set(90.0 + 3.0 * week, 1));
        auto workout = std::make_shared<fq::Workout>(QDate(2026, 11, 1).addDays(7 * week));
        workout->addExercise(exercise);
        user.addWorkout(workout);
    }

    const auto trends = fq::ProgressPredictor::predict(user, 4);
    QCOMPARE(trends.size(), std::size_t(1));
    QCOMPARE(trends[0].exercise, std::string("Bench Press"));
    QCOMPARE(trends[0].workouts, 4);
    QVERIFY(qAbs(trends[0].kgPerWeek - 3.1) < 1e-6);
    QVERIFY(qAbs(trends[0].current1RM - 99.0 * 31.0 / 30.0) < 1e-6);
    QVERIFY(qAbs(trends[0].predicted1RM - 111.0 * 31.0 / 30.0) < 1e-6);
}

void TstProgressPredictor::needsAtLeastThreeTrainingDays()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    auto bench = std::make_shared<const fq::ExerciseDefinition>(
        "Bench Press", fq::ExerciseCategory::Chest, false, 0.0, true, "barbell", "test");
    for (int day = 0; day < 2; ++day)
    {
        auto exercise = std::make_shared<fq::StrengthExercise>(bench);
        exercise->addSet(fq::Set(100.0, 5));
        auto workout = std::make_shared<fq::Workout>(QDate(2026, 11, 1).addDays(day));
        workout->addExercise(exercise);
        user.addWorkout(workout);
    }
    QVERIFY(fq::ProgressPredictor::predict(user).empty());
}

QTEST_APPLESS_MAIN(TstProgressPredictor)
#include "tst_progresspredictor.moc"
