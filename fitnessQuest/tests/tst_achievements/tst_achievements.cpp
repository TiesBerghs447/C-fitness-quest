#include <QtTest>
#include <algorithm>
#include "Achievements.h"

// Vereiste 53: test-driven development (= written test plan or unit tests)
// TstAchievements test de regels van Achievements: een nieuwe gebruiker heeft er nog geen, en
// een hoge streak of een hoog level ontgrendelt het juiste achievement.
class TstAchievements : public QObject
{
    Q_OBJECT
private slots:
    void newUserHasNoAchievements();
    void sevenDayStreakUnlocksStreakAchievement();
    void levelFiveUnlocksLevelAchievement();
    void sixDayStreakIsNotEnough();
    void getAllListsEveryAchievementWithStatus();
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

void TstAchievements::sevenDayStreakUnlocksStreakAchievement()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    user.setStreak(7);
    QVERIFY(contains(fq::Achievements::getUnlocked(user), "7 day streak"));
}

void TstAchievements::levelFiveUnlocksLevelAchievement()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    user.setLevel(5);
    QVERIFY(contains(fq::Achievements::getUnlocked(user), "Level 5"));
}

void TstAchievements::sixDayStreakIsNotEnough()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    user.setStreak(6);
    QVERIFY(!contains(fq::Achievements::getUnlocked(user), "7 day streak"));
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

QTEST_APPLESS_MAIN(TstAchievements)
#include "tst_achievements.moc"
