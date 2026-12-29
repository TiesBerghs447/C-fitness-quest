#include <QtTest>
#include "User.h"
#include "Workout.h"

#include <memory>

class TstUser : public QObject
{
    Q_OBJECT
private slots:
    void correctPasswordIsAccepted();
    void wrongPasswordIsRejected();
    void hashIsNotThePlainPassword();
    void sameHashAndSaltRestoreTheAccount();
    void presetWithSameNameIsReplaced();
    void streakFollowsWorkoutDays();
};

void TstUser::correctPasswordIsAccepted()
{
    fq::User u("ties", "geheim", 80.0, 180.0);
    QVERIFY(u.checkPassword("geheim"));
}

void TstUser::wrongPasswordIsRejected()
{
    fq::User u("ties", "geheim", 80.0, 180.0);
    QVERIFY(!u.checkPassword("fout"));
}

void TstUser::hashIsNotThePlainPassword()
{
    fq::User a("ties", "geheim", 80.0, 180.0);
    fq::User b("anna", "geheim", 60.0, 170.0);
    QVERIFY(a.getPasswordHash() != "geheim");
    QVERIFY(a.getPasswordHash() != b.getPasswordHash());   // andere salt
}

void TstUser::sameHashAndSaltRestoreTheAccount()
{
    fq::User a("ties", "geheim", 80.0, 180.0);
    fq::User restored("ties", a.getPasswordHash(), a.getSalt(), 80.0, 180.0);
    QVERIFY(restored.checkPassword("geheim"));
}

// Een preset opnieuw opslaan met dezelfde naam werkt hem bij in plaats van een tweede te maken.
void TstUser::presetWithSameNameIsReplaced()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    user.savePreset(fq::WorkoutPreset("Push", {{"Bench Press", 3}}));
    user.savePreset(fq::WorkoutPreset("Pull", {{"Pull Up", 3}}));
    user.savePreset(fq::WorkoutPreset("Push", {{"Bench Press", 3}, {"Dips", 4}}));

    QCOMPARE(user.getPresets().size(), std::size_t(2));
    QCOMPARE(user.getPresets()[0].getItems().size(), std::size_t(2));

    user.removePreset("Push");
    QCOMPARE(user.getPresets().size(), std::size_t(1));
    QCOMPARE(user.getPresets()[0].getName(), std::string("Pull"));
}

// Issue #1: de streak moet meetellen met workouts op opeenvolgende dagen.
void TstUser::streakFollowsWorkoutDays()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    QCOMPARE(user.getStreak(), 0);

    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 1)));
    QCOMPARE(user.getStreak(), 1);   // eerste workout

    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 1)));
    QCOMPARE(user.getStreak(), 1);   // zelfde dag telt niet dubbel

    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 2)));
    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 3)));
    QCOMPARE(user.getStreak(), 3);   // drie dagen op rij

    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 6)));
    QCOMPARE(user.getStreak(), 1);   // dagen overgeslagen: opnieuw beginnen
}

QTEST_APPLESS_MAIN(TstUser)
#include "tst_user.moc"
