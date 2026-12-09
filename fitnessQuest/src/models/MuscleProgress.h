#ifndef MUSCLEPROGRESS_H
#define MUSCLEPROGRESS_H

#include "Muscle.h"
#include <QDate>

// Vereiste 36: everything in one or more self-made useful namespace(s)
// MuscleProgress zit in namespace fq, net als de rest van Fitness Quest. Zo botst de naam
// nooit met klassen uit Qt of andere libraries.
namespace fq
{
class MuscleProgress
{
private:
    // Vereiste 31: useful member variabel
    // muscle, totalLoad, setCount en lastTrained vormen samen de voortgang van één spier.
    // Statistics gebruikt ze om te laten zien hoe vaak en hoe zwaar een spier getraind is.
    Muscle muscle;
    double totalLoad;
    int setCount;
    QDate lastTrained;
public:
    // Vereiste 30: default values in function definition
    // totalLoad, setCount en lastTrained hebben een standaardwaarde. MuscleProgress(muscle)
    // maakt een lege voortgang aan, de volledige variant kan een opgeslagen voortgang terugladen.
    MuscleProgress(Muscle muscle, double totalLoad = 0.0, int setCount = 0, QDate lastTrained = QDate());

    // Vereiste 23: at least 2 copy constructors
    // Kopieert de voortgang van één spier, bv. wanneer Statistics hem in de map stopt.
    MuscleProgress(const MuscleProgress& other);
    MuscleProgress& operator=(const MuscleProgress& other) = default;

    void addLoad(double load, const QDate& date);
    Muscle getMuscle() const;
    double getTotalLoad() const;
    int getSetCount() const;
    QDate getLastTrained() const;
};
}

#endif // MUSCLEPROGRESS_H
