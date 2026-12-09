#include <QtTest>
#include <stdexcept>
#include "Set.h"

// Vereiste 53: test-driven development (= written test plan or unit tests)
// Uitleg: TstSet bevat automatische unit tests (Qt Test) voor de klasse Set:
// volume, volume met lichaamsgewicht, Epley 1RM en de uitzondering bij een
// negatief gewicht. De tests zijn geschreven vanuit de verwachte uitkomst
// (bijv. 80 kg x 10 reps = 800) en draaien in een apart project, tst_set.
class TstSet : public QObject
{
    Q_OBJECT
private slots:
    void volumeIsWeightTimesReps();
    void volumeIncludesBodyweightLoad();
    void estimated1RMUsesEpley();
    void negativeWeightThrows();
    void setterRejectsNegativeWeight();
    void rpeIsLimitedToTen();
};

void TstSet::volumeIsWeightTimesReps()
{
    fq::Set s(80.0, 10);
    QCOMPARE(s.getVolume(), 800.0);
}

void TstSet::volumeIncludesBodyweightLoad()
{
    fq::Set s(0.0, 10);
    QCOMPARE(s.getVolume(70.0), 700.0);
}

void TstSet::estimated1RMUsesEpley()
{
    fq::Set s(80.0, 10);
    QCOMPARE(s.getEstimated1RM(), 80.0 * (1 + 10 / 30.0));
}

void TstSet::negativeWeightThrows()
{
    QVERIFY_EXCEPTION_THROWN(fq::Set(-5.0, 10), std::invalid_argument);
}

void TstSet::setterRejectsNegativeWeight()
{
    fq::Set s(50.0, 5);
    QVERIFY_EXCEPTION_THROWN(s.setWeightKg(-1.0), std::invalid_argument);
}

void TstSet::rpeIsLimitedToTen()
{
    fq::Set s(80.0, 10, 15);
    QCOMPARE(int(s.getRpe()), 10);
    QVERIFY(fq::Set(80.0, 10, 8) == fq::Set(80.0, 10, 8));
}

QTEST_APPLESS_MAIN(TstSet)
#include "tst_set.moc"