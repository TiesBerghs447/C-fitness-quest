#ifndef EXERCISEDATABASE_H
#define EXERCISEDATABASE_H

#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

#include "ExerciseDefinition.h"

namespace fq
{
class ExerciseDatabase
{
public:

    static ExerciseDefinition createBenchPress();

    static ExerciseDefinition createInclineBenchPress();

    static std::vector<ExerciseDefinition> getAllExercises();

private:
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