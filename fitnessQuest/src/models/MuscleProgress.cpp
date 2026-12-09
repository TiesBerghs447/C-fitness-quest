#include "MuscleProgress.h"
#include "Muscle.h"

namespace fq
{
// Vereiste 22: at least 2 parameterized constructors
// Deze constructor maakt direct een volledige voortgang aan voor één spier.
// Vereiste 25: member initialization in constructors (the stuff behind a colon)
// De velden krijgen hun waarde in de initialisatielijst achter de ':' en niet in de body.
fq::MuscleProgress::MuscleProgress(Muscle muscle, double totalLoad, int setCount, QDate lastTrained)
    : muscle(muscle), totalLoad(totalLoad), setCount(setCount), lastTrained(lastTrained)
{

}
MuscleProgress::MuscleProgress(const MuscleProgress& other)
    : muscle(other.muscle), totalLoad(other.totalLoad),
    setCount(other.setCount), lastTrained(other.lastTrained)
{
}

// Vereiste 29: useful member function
// addLoad() verwerkt één uitgevoerde set: de belasting wordt opgeteld, setCount gaat omhoog
// en lastTrained wordt bijgewerkt. Zo staat deze regel op één plek in plaats van in elke
// aanroeper.
// Vereiste 38: at least 4 useful const references for variables
// date is een const QDate&: geen kopie nodig en de functie kan de datum niet aanpassen.
void fq::MuscleProgress::addLoad(double load, const QDate& date)
{
    totalLoad += load;
    setCount++;
    lastTrained = date;
}

// Vereiste 32: useful getters and setters for member variables
// De getters zijn const en geven de waarden alleen-lezen vrij. Er is bewust geen setter:
// wijzigen kan alleen via addLoad(), zodat totalLoad en setCount nooit uit de pas lopen.
fq::Muscle fq::MuscleProgress::getMuscle() const
{
    return muscle;
}

double fq::MuscleProgress::getTotalLoad() const
{
    return totalLoad;
}

int fq::MuscleProgress::getSetCount() const
{
    return setCount;
}

QDate fq::MuscleProgress::getLastTrained() const
{
    return lastTrained;
}
}