#ifndef EXERCISECATEGORY_H
#define EXERCISECATEGORY_H

namespace fq
{
enum class ExerciseCategory
{
    // Chest
    Chest,

    // Shoulders
    Shoulders,

    // Back
    Back,

    // Arms
    Biceps,
    Triceps,
    Forearms,

    // Core
    Abs,

    // Lower Body
    Quadriceps,
    Hamstrings,
    Glutes,
    Calves,

    // Neck
    Neck,

    // Fysio: rustige oefeningen voor herstel en blessurepreventie (knie, schouder, rug, nek)
    Physio,

    // Mobiliteit: stretches. Bij deze oefeningen staat "herhalingen" voor het aantal seconden
    Mobility,

    // Cardio
    Running,
    Walking,
    Cycling,
    Swimming,
    OtherCardio
};

// Soort oefening, voor het filter in het zoekvenster. Meerdere categorieën vallen onder één soort.
enum class ExerciseType
{
    Strength,
    Physio,
    Stretch,
    Cardio
};

// Vereiste 33: correct usage of inline function
// Kleine functie die in een header staat en vaak wordt aangeroepen (bij elke oefening in de
// zoeklijst). inline voorkomt dat de linker klaagt over een dubbele definitie als meerdere .cpp
// bestanden deze header includen.
inline ExerciseType typeOf(ExerciseCategory category)
{
    switch (category)
    {
    case ExerciseCategory::Physio:
        return ExerciseType::Physio;
    case ExerciseCategory::Mobility:
        return ExerciseType::Stretch;
    case ExerciseCategory::Running:
    case ExerciseCategory::Walking:
    case ExerciseCategory::Cycling:
    case ExerciseCategory::Swimming:
    case ExerciseCategory::OtherCardio:
        return ExerciseType::Cardio;
    default:
        return ExerciseType::Strength;
    }
}
}

#endif // EXERCISECATEGORY_H