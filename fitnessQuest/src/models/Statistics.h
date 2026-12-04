#ifndef STATISTICS_H
#define STATISTICS_H

#include <map>
#include <vector>

#include "Muscle.h"
#include "MuscleProgress.h"
#include "Workout.h"

namespace fq
{
class Statistics
{
private:

public:
    Statistics();
    std::map<Muscle, MuscleProgress> calculateMuscleProgress(
        const std::vector<Workout>& workouts, double bodyWeightKg) const;
};
}

#endif // STATISTICS_H
