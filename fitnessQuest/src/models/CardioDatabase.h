#ifndef CARDIODATABASE_H
#define CARDIODATABASE_H

#include <vector>

#include "ExerciseDefinition.h"

namespace fq
{
// Cardio-oefeningen (hardlopen, wandelen, fietsen, zwemmen en overige cardio). Bij cardio staat
// "herhalingen" voor het aantal minuten, tenzij de uitleg iets anders zegt (bijvoorbeeld burpees).
class CardioDatabase
{
public:
    static std::vector<ExerciseDefinition> getCardioExercises();
};
}

#endif // CARDIODATABASE_H
