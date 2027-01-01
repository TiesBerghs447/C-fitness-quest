#include <QtTest>
#include <algorithm>
#include "Achievements.h"
#include "User.h"
#include "Workout.h"
#include "StrengthExercise.h"
#include "ExerciseDefinition.h"
#include "Set.h"

// Vereiste 53: test-driven development (= written test plan or unit tests)
// TstAchievements test de regels van Achievements: een nieuwe gebruiker heeft er nog geen, en
// een hoge streak of een hoog level ontgrendelt het juiste achievement.
class TstAchievements : public QObject
{
    Q_OBJECT
private slots:
    void newUserHasNoAchievements();
    void fourWeekStreakUnlocksStreakAchievement();
    void levelFiveUnlocksLevelAchievement();
    void threeWeekStreakIsNotEnough();
    void getAllListsEveryAchievementWithStatus();
    void heavySetUnlocksHundredKgClub();
    void bigThreeUnlocksThousandClub();
};

static bool contains(const std::vector<std::string>& list, const std::string& name)
{
    return std::find(list.begin(), list.end(), name) != list.end();
}

void TstAchievements::newUserHasNoAchievements()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    QVERIFY(fq::Achievements::getUnlocked(user).empty());
}

void TstAchievements::fourWeekStreakUnlocksStreakAchievement()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    user.setStreak(4);
    QVERIFY(contains(fq::Achievements::getUnlocked(user), "4 week streak"));
}

void TstAchievements::levelFiveUnlocksLevelAchievement()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    user.setLevel(5);
    QVERIFY(contains(fq::Achievements::getUnlocked(user), "Level 5"));
}

void TstAchievements::threeWeekStreakIsNotEnough()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    user.setStreak(3);
    QVERIFY(!contains(fq::Achievements::getUnlocked(user), "4 week streak"));
}

void TstAchievements::getAllListsEveryAchievementWithStatus()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    user.setLevel(5);
    const auto all = fq::Achievements::getAll(user);

    // getAll geeft ook de nog niet gehaalde achievements, en de status klopt met getUnlocked
    QVERIFY(all.size() > fq::Achievements::getUnlocked(user).size());
    for (const fq::AchievementStatus& status : all)
    {
        QCOMPARE(status.unlocked, contains(fq::Achievements::getUnlocked(user), status.name));
    }
}

// Een workout met één set van 100 kg ontgrendelt "100 kg club" en "First workout",
// maar nog niet "Flexibel" (daarvoor zijn 20 stretch-sets nodig).
void TstAchievements::heavySetUnlocksHundredKgClub()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    auto squat = std::make_shared<fq::StrengthExercise>(std::make_shared<const fq::ExerciseDefinition>());
    squat->addSet(fq::Set(100.0, 5));
    auto workout = std::make_shared<fq::Workout>(QDate::currentDate());
    workout->addExercise(squat);
    user.addWorkout(workout);

    const auto unlocked = fq::Achievements::getUnlocked(user);
    QVERIFY(contains(unlocked, "100 kg club"));
    QVERIFY(contains(unlocked, "First workout"));
    QVERIFY(!contains(unlocked, "Flexibel"));
}

// Squat + bankdrukken + deadlift: 150 + 120 + 184 = 454 kg is precies genoeg, 1 kg minder niet.
void TstAchievements::bigThreeUnlocksThousandClub()
{
    const auto lift = [](const std::string& name, double kg) {
        auto definition = std::make_shared<const fq::ExerciseDefinition>(
            name, fq::ExerciseCategory::Chest, false, 0.0, true, "barbell", "");
        auto exercise = std::make_shared<fq::StrengthExercise>(definition);
        exercise->addSet(fq::Set(kg, 1));
        return exercise;
    };
    for (const double deadlift : {183.0, 184.0})
    {
        fq::User user("ties", "geheim", 80.0, 180.0);
        auto workout = std::make_shared<fq::Workout>(QDate::currentDate());
        workout->addExercise(lift("Squat", 150.0));
        workout->addExercise(lift("Bench Press", 120.0));
        workout->addExercise(lift("Deadlift", deadlift));
        user.addWorkout(workout);
        QCOMPARE(contains(fq::Achievements::getUnlocked(user), "The 1000 Club"), deadlift == 184.0);
    }
}

QTEST_APPLESS_MAIN(TstAchievements)
#include "tst_achievements.moc"
