#include "MuscleProgress.h"
#include "Muscle.h"

fq::MuscleProgress::MuscleProgress(Muscle muscle, double totalLoad, int setCount, QDate lastTrained)
    : muscle(muscle), totalLoad(totalLoad), setCount(setCount), lastTrained(lastTrained)
{

}

void fq::MuscleProgress::addLoad(double load, const QDate& date)
{
    totalLoad += load;
    setCount++;
    lastTrained = date;
}

fq::Muscle fq::MuscleProgress::getMuscle() const
{
    return muscle;
}

double fq::MuscleProgress::getTotalLoad() const
{
    return totalLoad;
}

int fq::MuscleProgress::getSetCount() const
{
    return setCount;
}

QDate fq::MuscleProgress::getLastTrained() const
{
    return lastTrained;
}