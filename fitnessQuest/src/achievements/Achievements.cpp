#include "Achievements.h"

#include <functional>

namespace fq
{
// Vereiste 29: useful member function
// getUnlocked() bepaalt in één keer welke achievements een gebruiker heeft. De UI hoeft zelf niet
// te rekenen: ze vraagt alleen deze lijst op en laat hem zien.
// Vereiste 43: 2 useful (modern) call-by-references
// user is een const referentie: geen kopie van het hele account en de functie kan het niet wijzigen.
std::vector<std::string> Achievements::getUnlocked(const User& user)
{
    // Vereiste 49: useful usage of a lambda function
    // Elk achievement is een naam met een lambda die zegt wanneer hij gehaald is. Een nieuw
    // achievement toevoegen is één regel in deze lijst, de rest van de code blijft gelijk.
    // Vereiste 45: useful container class
    // De vector houdt de achievements in vaste volgorde, zodat de UI ze netjes kan tonen.
    const std::vector<std::pair<std::string, std::function<bool(const User&)>>> rules = {
        {"First workout",  [](const User& u) { return u.getWorkoutCount() >= 1; }},
        {"10 workouts",    [](const User& u) { return u.getWorkoutCount() >= 10; }},
        {"Level 5",        [](const User& u) { return u.getLevel() >= 5; }},
        {"7 day streak",   [](const User& u) { return u.getStreak() >= 7; }}
    };

    std::vector<std::string> unlocked;
    for (const auto& rule : rules)
    {
        if (rule.second(user))
        {
            unlocked.push_back(rule.first);
        }
    }
    return unlocked;
}
}