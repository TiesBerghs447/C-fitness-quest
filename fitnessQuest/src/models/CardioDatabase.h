#ifndef CARDIODATABASE_H
#define CARDIODATABASE_H

#include <vector>

#include "ExerciseDefinition.h"

namespace fq
{
// Cardio-oefeningen (hardlopen, wandelen, fietsen, zwemmen en overige cardio). In de workout krijgen
// ze een eigen blok met minuten, afstand, hartslag en bij de loopband ook de helling.
class CardioDatabase
{
public:
    static std::vector<ExerciseDefinition> getCardioExercises();
};
}

#endif // CARDIODATABASE_H
