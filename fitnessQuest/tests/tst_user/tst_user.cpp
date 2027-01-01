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
    void streakFollowsWorkoutWeeks();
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

// Issue #1: de streak moet meetellen met workouts. Hij telt weken op rij (maandag t/m zondag).
void TstUser::streakFollowsWorkoutWeeks()
{
    fq::User user("ties", "geheim", 80.0, 180.0);
    QCOMPARE(user.getStreak(), 0);

    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 1)));   // dinsdag
    QCOMPARE(user.getStreak(), 1);   // eerste workout

    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 6)));   // zondag, dezelfde week
    QCOMPARE(user.getStreak(), 1);

    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 7)));   // maandag erna
    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 20)));  // zondag van de week daarna
    QCOMPARE(user.getStreak(), 3);

    user.addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 21)));  // ook meteen de week erna
    user.addWorkout(std::make_shared<fq::Workout>(QDate(2027, 1, 3)));    // over de jaargrens
    QCOMPARE(user.getStreak(), 5);

    user.addWorkout(std::make_shared<fq::Workout>(QDate(2027, 1, 18)));   // een week overgeslagen
    QCOMPARE(user.getStreak(), 1);
}

QTEST_APPLESS_MAIN(TstUser)
#include "tst_user.moc"
