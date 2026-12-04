#include "Statistics.h"
#include "Exercise.h"
#include "ExerciseDefinition.h"

namespace fq
{
Statistics::Statistics() {}

std::map<Muscle, MuscleProgress> Statistics::calculateMuscleProgress(
    const std::vector<Workout>& workouts, double bodyWeightKg) const
{
    std::map<Muscle, MuscleProgress> result;

    for (const Workout& workout : workouts)
    {
        for (const auto& exercise : workout.getExercises())
        {
            for (const auto& [muscle, percentage] : exercise->getDefinition().getMuscleActivation())
            {
                // hier komt de berekening
            }
        }
    }

    return result;
}
}