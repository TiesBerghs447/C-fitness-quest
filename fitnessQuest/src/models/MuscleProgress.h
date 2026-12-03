#ifndef MUSCLEPROGRESS_H
#define MUSCLEPROGRESS_H

#include "Muscle.h"
#include <QDate>

namespace fq
{
class MuscleProgress
{
private:
    Muscle muscle;
    double totalLoad;
    int setCount;
    QDate lastTrained;
public:
    MuscleProgress(Muscle muscle, double totalLoad = 0.0, int setCount = 0, QDate lastTrained = QDate());
    void addLoad(double load, const QDate& date);
    Muscle getMuscle() const;
    double getTotalLoad() const;
    int getSetCount() const;
    QDate getLastTrained() const;
};
}

#endif // MUSCLEPROGRESS_H
