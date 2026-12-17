#ifndef WORKOUTPRESET_H
#define WORKOUTPRESET_H

#include <string>
#include <vector>

namespace fq
{
// Een preset is een workout-sjabloon: een naam en de oefeningen in vaste volgorde, bijvoorbeeld
// "Push" met Bench Press, Shoulder Press en Triceps Pushdown. Bij het laden krijgt elke oefening
// een leeg blok, zodat je meteen sets kunt invullen.
// De klasse is klein, dus de functies staan in de header (binnen de klasse zijn ze vanzelf inline).
class WorkoutPreset
{
public:
    // Vereiste 25: member initialization in constructors (the stuff behind a colon)
    // name en exercises worden meteen gevuld, niet eerst leeg gemaakt en daarna toegewezen.
    WorkoutPreset(const std::string& name, const std::vector<std::string>& exercises)
        : name(name), exercises(exercises)
    {
    }

    const std::string& getName() const { return name; }
    const std::vector<std::string>& getExercises() const { return exercises; }

private:
    std::string name;
    std::vector<std::string> exercises;   // namen uit de ExerciseDatabase
};
}

#endif // WORKOUTPRESET_H
