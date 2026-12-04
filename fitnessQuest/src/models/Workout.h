#ifndef WORKOUT_H
#define WORKOUT_H

#include <vector>
#include <memory>
#include <QDate>

namespace fq
{
class Exercise;

class Workout
{
private:
    // Vereiste 40: 2 useful and correct smart pointers
    // shared_ptr<Exercise>: de workout en de gebruiker (UI) delen dezelfde oefening, en de
    // oefening wordt vanzelf vrijgegeven als niemand hem meer gebruikt.
    // Vereiste 6: useful and correct object composition (explain why)
    // Een Workout bestaat uit Exercises: zonder workout is er geen geregistreerde oefening.
    std::vector<std::shared_ptr<Exercise>> exercises;
    QDate date;

public:
    Workout(const QDate& date);

    void addExercise(std::shared_ptr<Exercise> exercise);

    // Vereiste 39: at least 4 useful const references for functions
    // getExercises() geeft een const reference terug: Statistics kan de oefeningen lezen
    // zonder de hele vector te kopiëren en kan ze niet aanpassen.
    const std::vector<std::shared_ptr<Exercise>>& getExercises() const;

    double getTotalCalories(double bodyWeightKg) const;

    int getTotalXP(double bodyWeightKg) const;

    int getExerciseCount() const;

    QDate getDate() const;
};
}

#endif // WORKOUT_H