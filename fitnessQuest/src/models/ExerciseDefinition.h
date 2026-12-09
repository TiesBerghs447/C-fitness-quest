#ifndef EXERCISEDEFINITION_H
#define EXERCISEDEFINITION_H

#include <string>
#include <map>

#include "Muscle.h"
#include "ExerciseCategory.h"

namespace fq
{
class ExerciseDefinition
{
private:

    std::string name;

    ExerciseCategory category;

    std::map<Muscle, double> muscleActivation;

    bool bodyweightExercise;

    double bodyweightPercentage;

    bool canAddExternalWeight;

    std::string description;

    std::string equipment;

    double metValue;


public:

    ExerciseDefinition();

    ExerciseDefinition(
        const std::string& name,
        ExerciseCategory category,
        bool bodyweightExercise,
        double bodyweightPercentage,
        bool canAddExternalWeight,
        const std::string& equipment,
        const std::string& description,
        double metValue = 5.0
        );

    std::string getName() const;

    ExerciseCategory getCategory() const;

    bool isBodyweightExercise() const;

    double getBodyweightPercentage() const;

    bool canUseExternalWeight() const;

    std::string getEquipment() const;

    std::string getDescription() const;

    // Vereiste 39: at least 4 useful const references for functions
    // Geeft een const referentie naar de map terug: Statistics leest de spierverdeling zonder
    // kopie en kan hem niet aanpassen.
    void addMuscleActivation(
        Muscle muscle,
        double percentage);

    const std::map<Muscle,double>&
    getMuscleActivation() const;

    double getTotalActivation() const;

    double getMetValue() const;
};
}

#endif // EXERCISEDEFINITION_H