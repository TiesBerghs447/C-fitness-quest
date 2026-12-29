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
CardioExercise::CardioExercise(std::shared_ptr<const ExerciseDefinition> definition, int durationMinutes, double distanceKm, std::uint8_t avgHeartRate, double inclinePercent)
    :Exercise(definition, durationMinutes), distanceKm(distanceKm), avgHeartRate(avgHeartRate), inclinePercent(inclinePercent)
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

double CardioExercise::getInclinePercent() const
{
    return inclinePercent;
}

// Vereiste 5: useful and correct polymorphism (explain why)
// Cardio rekent calorieën met MET x lichaamsgewicht x duur, kracht op basis van sets.
// Workout roept calculateCalories aan op elke Exercise, zonder het verschil te kennen.
// Vereiste 27: useful proven (dynamic) polymorphism
// Welke versie wordt uitgevoerd wordt pas tijdens het draaien bepaald (virtual), via de
// Exercise-pointer in Workout. Hier wordt dus de cardio-versie aangeroepen.
// Vereiste 60: a nice extra that you think that should deserve grading (stuff you put time in and is not rewarded by an item above)
// Sportwetenschap in de berekening: MET-waarden per oefening en de ACSM-formule met helling,
// zodat calorieën voor wandelen en lopen realistisch zijn in plaats van een vast getal.
// Met helling en een bekende afstand gebruiken we de ACSM-formules voor lopen en wandelen
// (American College of Sports Medicine). Die rekenen het zuurstofverbruik (VO2, ml/kg/min) uit
// snelheid (m/min) en helling (als fractie, 10 % = 0.10):
//   wandelen (< 8 km/u): VO2 = 0.1 x snelheid + 1.8 x snelheid x helling + 3.5
//   hardlopen:           VO2 = 0.2 x snelheid + 0.9 x snelheid x helling + 3.5
// MET = VO2 / 3.5, en calorieën = MET x lichaamsgewicht x uren. Zonder afstand weten we de
// snelheid niet: dan nemen we de MET-waarde van de oefening en tellen we per procent helling
// 12 % extra op (dat is ongeveer wat de formule geeft bij gewoon wandeltempo).
double CardioExercise::calculateCalories(double bodyWeightKg) const
{
    const double hours = getDurationMinutes() / 60.0;
    if (hours <= 0.0)
    {
        return 0.0;
    }

    const double grade = inclinePercent / 100.0;
    double met = getDefinition().getMetValue() * (1.0 + 0.12 * inclinePercent);

    if (distanceKm > 0.0 && inclinePercent > 0.0)
    {
        const double speed = distanceKm * 1000.0 / getDurationMinutes();   // meter per minuut
        const bool running = speed >= 134.0;                                 // 134 m/min = 8 km/u
        const double vo2 = running ? 0.2 * speed + 0.9 * speed * grade + 3.5
                                   : 0.1 * speed + 1.8 * speed * grade + 3.5;
        met = vo2 / 3.5;
    }
    return met * bodyWeightKg * hours;
}
// Vereiste 5: useful and correct polymorphism (explain why)
// Cardio verdient XP op afstand (20 XP per km) of, zonder afstand, op de duur in minuten,
// met extra XP voor een helling.
// Kracht rekent op volume. Workout vraagt alleen "hoeveel XP?" en elk type antwoordt anders.
// Vereiste 27: useful proven (dynamic) polymorphism
// Door virtual wordt tijdens het draaien de versie van het echte type gekozen.
// Een helling maakt het zwaarder, dus per procent helling krijg je 10 % meer XP.
int CardioExercise::calculateXP(double) const
{
    const double base = distanceKm > 0 ? distanceKm * 20 : getDurationMinutes();
    return static_cast<int>(base * (1.0 + inclinePercent / 10.0));
}
}
