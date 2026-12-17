#include "Achievements.h"

#include <algorithm>
#include <functional>

namespace fq
{
namespace
{
struct Rule
{
    std::string name;
    std::string description;
    int target;
    std::function<int(const User&)> progress;   // hoe ver de gebruiker nu is
};

// Vereiste 49: useful usage of a lambda function
// Elk achievement is een naam, een doel en een lambda die zegt hoe ver de gebruiker is. Een nieuw
// achievement toevoegen is één regel in deze lijst, de rest van de code blijft gelijk.
// Vereiste 45: useful container class
// De vector houdt de achievements in vaste volgorde, zodat de UI ze netjes kan tonen.
const std::vector<Rule>& rules()
{
    static const std::vector<Rule> list = {
        {"First workout", "Sla je eerste workout op", 1,  [](const User& u) { return u.getWorkoutCount(); }},
        {"10 workouts",   "Sla 10 workouts op",       10, [](const User& u) { return u.getWorkoutCount(); }},
        {"25 workouts",   "Sla 25 workouts op",       25, [](const User& u) { return u.getWorkoutCount(); }},
        {"Level 5",       "Bereik level 5",           5,  [](const User& u) { return u.getLevel(); }},
        {"Level 10",      "Bereik level 10",          10, [](const User& u) { return u.getLevel(); }},
        {"7 day streak",  "Train 7 dagen op rij",     7,  [](const User& u) { return u.getStreak(); }}
    };
    return list;
}
}

// Vereiste 29: useful member function
// getAll() bepaalt in één keer welke achievements een gebruiker heeft. De UI hoeft zelf niet
// te rekenen: ze vraagt alleen deze lijst op en laat hem zien.
// Vereiste 43: 2 useful (modern) call-by-references
// user is een const referentie: geen kopie van het hele account en de functie kan het niet wijzigen.
std::vector<AchievementStatus> Achievements::getAll(const User& user)
{
    std::vector<AchievementStatus> result;
    for (const Rule& rule : rules())
    {
        const int current = std::min(rule.progress(user), rule.target);
        result.push_back({rule.name, rule.description, current >= rule.target, current, rule.target});
    }
    return result;
}

std::vector<AchievementStatus> Achievements::getAlmostDone(const User& user, std::size_t maxCount)
{
    std::vector<AchievementStatus> open;
    for (const AchievementStatus& status : getAll(user))
    {
        if (!status.unlocked)
        {
            open.push_back(status);
        }
    }

    // Hoogste percentage eerst: a.current / a.target > b.current / b.target, zonder delen.
    std::stable_sort(open.begin(), open.end(), [](const AchievementStatus& a, const AchievementStatus& b) {
        return a.current * b.target > b.current * a.target;
    });

    if (open.size() > maxCount)
    {
        open.resize(maxCount);
    }
    return open;
}

std::vector<std::string> Achievements::getUnlocked(const User& user)
{
    std::vector<std::string> unlocked;
    for (const AchievementStatus& status : getAll(user))
    {
        if (status.unlocked)
        {
            unlocked.push_back(status.name);
        }
    }
    return unlocked;
}
}
