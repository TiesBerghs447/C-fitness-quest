#include <QtTest>
#include "MuscleProgress.h"

class TstMuscleProgress : public QObject
{
    Q_OBJECT
private slots:
    void startsEmpty();
    void addLoadAccumulates();
};

void TstMuscleProgress::startsEmpty()
{
    fq::MuscleProgress p(fq::Muscle::MiddleChest);
    QCOMPARE(p.getTotalLoad(), 0.0);
    QCOMPARE(p.getSetCount(), 0);
    QVERIFY(!p.getLastTrained().isValid());
}

void TstMuscleProgress::addLoadAccumulates()
{
    fq::MuscleProgress p(fq::Muscle::MiddleChest);
    p.addLoad(800.0, QDate(2026, 12, 1));
    p.addLoad(400.0, QDate(2026, 12, 3));
    QCOMPARE(p.getTotalLoad(), 1200.0);
    QCOMPARE(p.getSetCount(), 2);
    QCOMPARE(p.getLastTrained(), QDate(2026, 12, 3));
}

QTEST_APPLESS_MAIN(TstMuscleProgress)
#include "tst_muscleprogress.moc"