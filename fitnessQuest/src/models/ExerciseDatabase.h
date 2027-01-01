#ifndef EXERCISEDATABASE_H
#define EXERCISEDATABASE_H

#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

#include "ExerciseCategory.h"
#include "ExerciseDefinition.h"

namespace fq
{
class ExerciseDatabase
{
public:

    static ExerciseDefinition createBenchPress();

    static ExerciseDefinition createInclineBenchPress();

    static std::vector<ExerciseDefinition> getAllExercises();

    // De oefeningen van deze soort die de spier het meest gebruiken, beste eerst (hoogstens count).
    static std::vector<ExerciseDefinition> bestFor(Muscle muscle, ExerciseType type, std::size_t count);

private:
    // Vereiste 35: useful friend function or class
    // RecoveryDatabase en CardioDatabase mogen de private hulpfunctie make() gebruiken. Zo maken
    // de fysio-, stretch- en cardiolijsten hun oefeningen op precies dezelfde manier, zonder dat
    // make() publiek wordt.
    friend class RecoveryDatabase;
    friend class CardioDatabase;

    static ExerciseDefinition make(const std::string& name,
                                   ExerciseCategory category,
                                   bool bodyweightExercise,
                                   double bodyweightPercentage,
                                   bool canAddExternalWeight,
                                   const std::string& equipment,
                                   const std::string& description,
                                   std::initializer_list<std::pair<Muscle, double>> muscles);
};
}

#endif // EXERCISEDATABASE_H