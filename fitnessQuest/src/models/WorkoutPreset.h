#ifndef WORKOUTPRESET_H
#define WORKOUTPRESET_H

#include <string>
#include <vector>

namespace fq
{
// Een preset is een workout-sjabloon: een naam en de oefeningen in vaste volgorde, met per
// oefening hoeveel sets je toen had. Bijvoorbeeld "Push": Bench Press 3 sets, Dips 4 sets.
// Bij het laden krijgt elke oefening een blok met dat aantal lege sets.
// De klasse is klein, dus de functies staan in de header (binnen de klasse zijn ze vanzelf inline).
class WorkoutPreset
{
public:
    struct Item
    {
        Item(const std::string& exercise, int sets) : exercise(exercise), sets(sets) {}

        std::string exercise;   // naam uit de ExerciseDatabase
        int sets;               // bij cardio altijd 1 (een cardioblok heeft geen sets)
    };

    // Vereiste 25: member initialization in constructors (the stuff behind a colon)
    // name en items worden meteen gevuld, niet eerst leeg gemaakt en daarna toegewezen.
    WorkoutPreset(const std::string& name, const std::vector<Item>& items)
        : name(name), items(items)
    {
    }

    const std::string& getName() const { return name; }
    const std::vector<Item>& getItems() const { return items; }

private:
    std::string name;
    std::vector<Item> items;
};
}

#endif // WORKOUTPRESET_H
