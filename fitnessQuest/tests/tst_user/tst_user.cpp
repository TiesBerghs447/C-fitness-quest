#include <QtTest>
#include "User.h"

class TstUser : public QObject
{
    Q_OBJECT
private slots:
    void correctPasswordIsAccepted();
    void wrongPasswordIsRejected();
    void hashIsNotThePlainPassword();
    void sameHashAndSaltRestoreTheAccount();
    void presetWithSameNameIsReplaced();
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
    user.savePreset(fq::WorkoutPreset("Push", {"Bench Press"}));
    user.savePreset(fq::WorkoutPreset("Pull", {"Pull Up"}));
    user.savePreset(fq::WorkoutPreset("Push", {"Bench Press", "Dips"}));

    QCOMPARE(user.getPresets().size(), std::size_t(2));
    QCOMPARE(user.getPresets()[0].getExercises().size(), std::size_t(2));

    user.removePreset("Push");
    QCOMPARE(user.getPresets().size(), std::size_t(1));
    QCOMPARE(user.getPresets()[0].getName(), std::string("Pull"));
}

QTEST_APPLESS_MAIN(TstUser)
#include "tst_user.moc"