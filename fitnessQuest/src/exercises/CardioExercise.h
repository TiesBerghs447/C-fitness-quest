#ifndef CARDIOEXERCISE_H
#define CARDIOEXERCISE_H

#include "Exercise.h"
#include <cstdint>

namespace fq
{
// Vereiste 4: useful and correct inheritance (explain why)
// Cardio is een Exercise, maar heeft eigen gegevens (afstand, hartslag) in plaats van sets.
// Door te erven delen we definitie en duur, en kan Workout beide soorten zonder verschil gebruiken.
class CardioExercise : public Exercise
{

private:
    double distanceKm;
    std::uint8_t avgHeartRate;
    double inclinePercent;   // helling van de loopband in procent, 0 = vlak of geen loopband

public:
    // Vereiste 30: default values in function definition
    // avgHeartRate is optioneel: zonder hartslagmeter wordt het 0 ("onbekend").
    CardioExercise(std::shared_ptr<const ExerciseDefinition> definition, int durationMinutes, double distanceKm, std::uint8_t avgHeartRate = 0, double inclinePercent = 0.0);
    CardioExercise(std::shared_ptr<const ExerciseDefinition> definition, int durationMinutes);
    double getDistanceKm() const;
    std::uint8_t getAvgHeartRate() const;
    double getInclinePercent() const;
    double calculateCalories(double bodyWeightKg) const override;
    int calculateXP(double bodyWeightKg) const override;
};

}

#endif // CARDIOEXERCISE_H
