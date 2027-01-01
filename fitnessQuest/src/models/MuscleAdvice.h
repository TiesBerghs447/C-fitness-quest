#ifndef MUSCLEADVICE_H
#define MUSCLEADVICE_H

#include <QDate>
#include <QString>
#include <QStringList>
#include <map>
#include <vector>

#include "Muscle.h"
#include "Workout.h"

namespace fq
{
// Wat de body map over één spier weet, voor de uitleg onder het lichaam.
struct MuscleInfo
{
    double load = 0.0;      // 0 tot 1 ten opzichte van de zwaarst belaste spier
    double sets = 0.0;      // gewogen sets (zie weightedSets)
    QDate lastTrained;      // ongeldig = niet getraind
};

// Advies en controles over spieren, los van de UI zodat je ze met unit tests kunt controleren.
class MuscleAdvice
{
public:
    // Sets per spier. Een set telt voor de spier mee naar verhouding van de belangrijkste spier van
    // de oefening: bij bankdrukken is een set 1 voor de middelste borst en ongeveer 0,3 voor de triceps.
    static std::map<Muscle, double> weightedSets(const std::vector<Workout>& workouts);

    // Waarschuwingen als spieren die tegen elkaar in werken heel scheef getraind zijn, zoals
    // borst tegenover rug of quadriceps tegenover hamstrings. rawLoads = belasting per spier.
    static QStringList balanceWarnings(const std::map<Muscle, double>& rawLoads);

    // Uitleg bij een spier als HTML: hoeveel, wanneer, sets per week, advies en de beste oefeningen
    // met een link "add:<naam>" om hem aan de workout toe te voegen. weeks = lengte van de periode
    // in weken (0 = één workout).
    static QString html(Muscle muscle, const MuscleInfo& info, double weeks, const QDate& today);
};
}

#endif // MUSCLEADVICE_H
