#include "Statistics.h"
#include "Exercise.h"
#include "ExerciseDefinition.h"

namespace fq
{
Statistics::Statistics() {}

// Vereiste 29: useful member function
// calculateMuscleProgress() zet een lijst workouts om in één MuscleProgress per spier.
// De UI en de aanbevelingen hoeven zelf niet te rekenen: ze vragen alleen dit resultaat op.
std::map<Muscle, MuscleProgress> Statistics::calculateMuscleProgress(
    const std::vector<Workout>& workouts, double bodyWeightKg) const
{
    // Vereiste 45: useful container class
    // std::map koppelt elke spier aan zijn MuscleProgress. Zo vind je de voortgang van een spier
    // direct op sleutel en komt elke spier maar één keer voor.
    std::map<Muscle, MuscleProgress> result;

    // Vereiste 38: at least 4 useful const references for variables
    // workout en exercise zijn const referenties: geen kopie van een hele workout of oefening
    // en de berekening kan ze niet per ongeluk wijzigen.
    // Vereiste 27: useful proven (dynamic) polymorphism
    // exercise->calculateXP() roept de versie van het echte type aan (kracht of cardio),
    // zonder dat Statistics het verschil hoeft te kennen.
    for (const Workout& workout : workouts)
    {
        for (const auto& exercise : workout.getExercises())
        {
            double load = exercise->calculateXP(bodyWeightKg);
            for (const auto& [muscle, percentage] : exercise->getDefinition().getMuscleActivation())
            {
                auto it = result.find(muscle);
                if (it == result.end())
                {
                    it = result.emplace(muscle, MuscleProgress(muscle)).first;
                }
                it->second.addLoad(load * percentage, workout.getDate());
            }
        }
    }

    return result;
}

std::future<std::map<Muscle, MuscleProgress>> Statistics::calculateMuscleProgressAsync(
    std::vector<Workout> workouts, double bodyWeightKg) const
{
    // De lambda krijgt een kopie van deze (lege) Statistics en van de workouts mee: de thread is
    // daardoor niet afhankelijk van objecten die intussen kunnen verdwijnen.
    return std::async(std::launch::async,
        [stats = *this, workouts = std::move(workouts), bodyWeightKg]()
        {
            return stats.calculateMuscleProgress(workouts, bodyWeightKg);
        });
}
}
