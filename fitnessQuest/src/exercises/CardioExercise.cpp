#include "CardioExercise.h"
#include "ExerciseDefinition.h"

namespace fq
{
// Vereiste 22: at least 2 parameterized constructors
// Maakt een cardio-oefening met duur, afstand en optioneel de gemiddelde hartslag.
// Vereiste 25: member initialization in constructors (the stuff behind a colon)
// De basisklasse en beide velden worden in de initialisatielijst gezet.
// Vereiste 37: 2 useful unsigned chars or other better usage of memory efficient type
// avgHeartRate is een uint8_t (0-255): een hartslag past daar altijd in en het spaart geheugen.
CardioExercise::CardioExercise(std::shared_ptr<const ExerciseDefinition> definition, int durationMinutes, double distanceKm, std::uint8_t avgHeartRate)
    :Exercise(definition, durationMinutes), distanceKm(distanceKm), avgHeartRate(avgHeartRate)
{

}

// Vereiste 26: constructor forwarding
// Deze constructor (oefening zonder afstand, bv. roeien op tijd) roept de constructor hierboven
// aan met afstand 0.0. Zo staat de initialisatie op één plek en schrijf ik die niet twee keer.
CardioExercise::CardioExercise(std::shared_ptr<const ExerciseDefinition> definition, int durationMinutes)
    : CardioExercise(definition, durationMinutes, 0.0)
{

}

// Vereiste 32: useful getters and setters for member variables
// De velden zijn private (encapsulation). De getters geven ze alleen-lezen vrij.
double CardioExercise::getDistanceKm() const
{
    return distanceKm;
}

// Vereiste 32: useful getters and setters for member variables
// De velden zijn private (encapsulation). De getters geven ze alleen-lezen vrij.
std::uint8_t CardioExercise::getAvgHeartRate() const
{
    return avgHeartRate;
}

// Vereiste 5: useful and correct polymorphism (explain why)
// Cardio rekent calorieën met MET x lichaamsgewicht x duur, kracht op basis van sets.
// Workout roept calculateCalories aan op elke Exercise, zonder het verschil te kennen.
double CardioExercise::calculateCalories(double bodyWeightKg) const
{
    return definition->getMetValue() * bodyWeightKg * (durationMinutes / 60);
}

int CardioExercise::calculateXP(double) const
{
    if(distanceKm > 0)
    {
        return (distanceKm * 20);
    }
    return durationMinutes;
}
}
