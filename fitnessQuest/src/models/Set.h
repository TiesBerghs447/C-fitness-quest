#ifndef SET_H
#define SET_H

#include <cstdint>

namespace fq
{

// Vereiste 53: test-driven development (= written test plan or unit tests)
// Uitleg: TstSet bevat automatische unit tests (Qt Test) voor de klasse Set:
// volume, volume met lichaamsgewicht, Epley 1RM en de uitzondering bij een
// negatief gewicht. De tests zijn geschreven vanuit de verwachte uitkomst
// (bijv. 80 kg x 10 reps = 800) en draaien in een apart project, tst_set.
class Set
{
private:
    // Vereiste 37: 2 useful unsigned chars or other better usage of memory efficient type
    // reps en rpe zijn std::uint8_t (1 byte, 0-255) in plaats van int (4 bytes). Een set heeft
    // nooit meer dan 255 reps en RPE gaat maar tot 10, en na een jaar trainen heb je duizenden sets.
    // Vereiste 31: useful member variable
    // weightKg, reps en rpe zijn de gegevens van één uitgevoerde set (bijvoorbeeld 80 kg x 10).
    // Ze zijn de basis voor alle berekeningen in Set (volume, 1RM).

    double weightKg = 0.0;
    std::uint8_t reps, rpe;
public:
    Set();

    // Vereiste 23: at least 2 copy constructors
    // Maakt een kopie van een bestaande set (bv. als een set in een vector wordt gezet). We schrijven
    // hem zelf uit, zodat zichtbaar is dat elk veld wordt overgenomen.
    Set(const Set& other);
    // Als je zelf een kopieerconstructor schrijft, hoort de toewijzing (=) er ook bij (rule of three).
    Set& operator=(const Set& other) = default;

    // Vereiste 30: default values in function definition
    // rpe heeft standaard waarde 0 ("niet ingevuld"), dus Set(80, 10) werkt zonder rpe.
    Set(double weightKg, std::uint8_t reps, std::uint8_t rpe = 0);

    // Vereiste 33: correct usage of inline function
    // Deze getters zijn één regel en worden heel vaak aangeroepen. Inline in de header laat de
    // compiler de aanroep vervangen door de waarde zelf, dat is sneller dan een echte functie-aanroep.
    inline double getWeightKg() const { return weightKg; }
    inline std::uint8_t getReps() const { return reps; }
    inline std::uint8_t getRpe() const { return rpe; }

    void setWeightKg(double weightKg);
    double getVolume(double bodyweightLoadKg = 0.0) const;
    double getEstimated1RM(double bodyweightLoadKg = 0.0) const;

    // Vereiste 35: useful friend function or class
    // operator== is een friend: hij staat buiten de klasse maar mag de private velden lezen. Zo kan
    // je twee sets met == vergelijken (handig in tests en om dubbele sets te herkennen) zonder dat
    // weightKg, reps en rpe publiek hoeven te worden.
    friend bool operator==(const Set& a, const Set& b);
};

bool operator==(const Set& a, const Set& b);

}
#endif // SET_H
