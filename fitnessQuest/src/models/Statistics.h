#ifndef STATISTICS_H
#define STATISTICS_H

#include <future>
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

    // Vereiste 50: useful usage of threads
    // Rekent de spierbelasting op een aparte thread (std::async), zodat de UI niet bevriest
    // bij veel workouts. De workouts worden als kopie meegegeven: de thread werkt dan met zijn
    // eigen lijst en er is geen gedeeld geheugen dat tegelijk gewijzigd kan worden (geen data race).
    // Met .get() op de teruggegeven future haal je het resultaat op zodra het klaar is.
    std::future<std::map<Muscle, MuscleProgress>> calculateMuscleProgressAsync(
        std::vector<Workout> workouts, double bodyWeightKg) const;
};
}

#endif // STATISTICS_H
