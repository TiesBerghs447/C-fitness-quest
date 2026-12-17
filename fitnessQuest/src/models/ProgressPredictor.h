#ifndef PROGRESSPREDICTOR_H
#define PROGRESSPREDICTOR_H

#include <string>
#include <utility>
#include <vector>

namespace fq
{
class User;

// Rechte lijn y = intercept + slope * x
struct LinearFit
{
    double intercept = 0.0;
    double slope = 0.0;
};

// Krachttrend van één oefening
struct StrengthTrend
{
    std::string exercise;
    int workouts = 0;           // aantal trainingsdagen met deze oefening
    double current1RM = 0.0;    // geschatte 1RM volgens de lijn op de laatste trainingsdag
    double kgPerWeek = 0.0;     // stijging (of daling) van de 1RM per week
    double predicted1RM = 0.0;  // geschatte 1RM over weeksAhead weken
};

// Voorspelt hoe je sterker wordt. Per oefening neemt hij de beste geschatte 1RM (Epley) van elke
// trainingsdag en trekt daar met lineaire regressie (kleinste kwadraten) een rechte lijn door.
class ProgressPredictor
{
public:
    // Past een rechte lijn op punten (x, y). Bij minder dan 2 verschillende x-waarden is er geen
    // lijn te bepalen; dan is de helling 0 en het snijpunt het gemiddelde.
    static LinearFit fitLine(const std::vector<std::pair<double, double>>& points);

    // Vereiste 30: default values in function definition
    // Standaard 4 weken vooruit en minstens 3 trainingsdagen, anders is een trend niet betrouwbaar.
    static std::vector<StrengthTrend> predict(const User& user, int weeksAhead = 4, int minWorkouts = 3);
};
}

#endif // PROGRESSPREDICTOR_H
