#ifndef RECOVERYDATABASE_H
#define RECOVERYDATABASE_H

#include <vector>

#include "ExerciseDefinition.h"

namespace fq
{
// Oefeningen voor herstel: fysio-oefeningen (blessurepreventie en revalidatie) en stretches.
// Ze staan los van ExerciseDatabase, omdat ze anders gebruikt worden dan krachtoefeningen:
// licht of zonder gewicht, en bij stretches staat "herhalingen" voor het aantal seconden.
class RecoveryDatabase
{
public:
    static std::vector<ExerciseDefinition> getPhysioExercises();
    static std::vector<ExerciseDefinition> getStretchExercises();
};
}

#endif // RECOVERYDATABASE_H
