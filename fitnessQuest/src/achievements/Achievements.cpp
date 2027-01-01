#include "Achievements.h"

#include "Workout.h"
#include "StrengthExercise.h"
#include "CardioExercise.h"
#include "ExerciseDefinition.h"
#include "Set.h"

#include <QDate>
#include <algorithm>
#include <functional>
#include <set>

namespace fq
{
namespace
{
// Alle getallen die de achievements nodig hebben, één keer berekend uit de opgeslagen workouts.
// Zo hoeft niet elke regel opnieuw door alle workouts, oefeningen en sets te lopen.
struct Totals
{
    int sets = 0;
    int reps = 0;
    double volumeKg = 0.0;
    double heaviestKg = 0.0;
    int physioSets = 0;
    int stretchSets = 0;
    int weekendWorkouts = 0;
    int bigWorkouts = 0;              // workouts met 5 of meer oefeningen
    double benchKg = 0.0;             // zwaarste set per hoofdlift, voor onder andere The 1000 Club
    double squatKg = 0.0;
    double deadliftKg = 0.0;
    int pullUpReps = 0;               // pull ups en chin ups samen
    int pushUpReps = 0;
    double cardioKm = 0.0;
    int cardioMinutes = 0;
    std::set<std::string> exercises;  // verschillende oefeningen die ooit gedaan zijn
    std::set<int> categories;         // verschillende spiergroepen/categorieën
};

// Vereiste 43: 2 useful (modern) call-by-references
// user komt binnen als const referentie: alle workouts worden gelezen zonder het account te kopiëren.
Totals computeTotals(const User& user)
{
    Totals totals;
    for (const auto& workout : user.getWorkouts())
    {
        if (workout == nullptr)
        {
            continue;
        }

        const int day = workout->getDate().dayOfWeek();   // 6 = zaterdag, 7 = zondag
        if (day >= 6)
        {
            ++totals.weekendWorkouts;
        }
        if (workout->getExerciseCount() >= 5)
        {
            ++totals.bigWorkouts;
        }

        for (const auto& exercise : workout->getExercises())
        {
            // Vereiste 27: useful proven (dynamic) polymorphism
            // De workout bewaart gewone Exercise-pointers. Alleen een StrengthExercise heeft sets,
            // dus met dynamic_pointer_cast vragen we tijdens het draaien welk soort oefening het is.
            // Vereiste 46: useful usage of nullptr
            // Is het geen krachtoefening (bijvoorbeeld cardio), dan geeft de cast nullptr en slaan we hem over.
            if (const auto cardio = std::dynamic_pointer_cast<CardioExercise>(exercise))
            {
                totals.cardioKm += cardio->getDistanceKm();
                totals.cardioMinutes += cardio->getDurationMinutes();
            }

            const auto strength = std::dynamic_pointer_cast<StrengthExercise>(exercise);
            if (strength == nullptr)
            {
                continue;
            }

            const ExerciseCategory category = strength->getDefinition().getCategory();
            totals.exercises.insert(strength->getName());
            totals.categories.insert(static_cast<int>(category));
            totals.volumeKg += strength->getTotalVolume(user.getWeight());
            const std::string name = strength->getName();

            for (const Set& set : strength->getSets())
            {
                ++totals.sets;
                totals.reps += set.getReps();
                totals.heaviestKg = std::max(totals.heaviestKg, set.getWeightKg());
                if (name == "Bench Press")
                {
                    totals.benchKg = std::max(totals.benchKg, set.getWeightKg());
                }
                else if (name == "Squat")
                {
                    totals.squatKg = std::max(totals.squatKg, set.getWeightKg());
                }
                else if (name == "Deadlift" || name == "Sumo Deadlift")
                {
                    totals.deadliftKg = std::max(totals.deadliftKg, set.getWeightKg());
                }
                else if (name == "Pull Up" || name == "Chin Up")
                {
                    totals.pullUpReps += set.getReps();
                }
                else if (name == "Push Up")
                {
                    totals.pushUpReps += set.getReps();
                }
                if (category == ExerciseCategory::Physio)
                {
                    ++totals.physioSets;
                }
                else if (category == ExerciseCategory::Mobility)
                {
                    ++totals.stretchSets;
                }
            }
        }
    }
    return totals;
}

// Gewicht als percentage van het lichaamsgewicht; zonder lichaamsgewicht telt het niet.
int percentOfBodyWeight(double kg, const User& user)
{
    return user.getWeight() > 0.0 ? static_cast<int>(kg * 100.0 / user.getWeight()) : 0;
}

struct Rule
{
    std::string name;
    std::string description;
    int target;
    std::function<int(const User&, const Totals&)> progress;   // hoe ver de gebruiker nu is
};

// Vereiste 60: a nice extra that you think that should deserve grading (stuff you put time in and is not rewarded by an item above)
// Gamification: XP, levels en 39 achievements met voortgang. Ze motiveren om vaker en gevarieerder te
// trainen; een nieuw achievement geeft een melding in de app en een signaal naar het bord.
// Vereiste 49: useful usage of a lambda function
// Elk achievement is een naam, een doel en een lambda die zegt hoe ver de gebruiker is. Een nieuw
// achievement toevoegen is één regel in deze lijst, de rest van de code blijft gelijk.
// Vereiste 45: useful container class
// De vector houdt de achievements in vaste volgorde, zodat de UI ze netjes kan tonen.
// Vereiste 12: no globals, but statics if needed
// De lijst is een static binnen de functie: hij wordt één keer gemaakt en is niet globaal zichtbaar.
const std::vector<Rule>& rules()
{
    static const std::vector<Rule> list = {
        // Aantal workouts
        {"First workout", "Sla je eerste workout op", 1,   [](const User& u, const Totals&) { return u.getWorkoutCount(); }},
        {"5 workouts",    "Sla 5 workouts op",        5,   [](const User& u, const Totals&) { return u.getWorkoutCount(); }},
        {"10 workouts",   "Sla 10 workouts op",       10,  [](const User& u, const Totals&) { return u.getWorkoutCount(); }},
        {"25 workouts",   "Sla 25 workouts op",       25,  [](const User& u, const Totals&) { return u.getWorkoutCount(); }},
        {"50 workouts",   "Sla 50 workouts op",       50,  [](const User& u, const Totals&) { return u.getWorkoutCount(); }},
        {"100 workouts",  "Sla 100 workouts op",      100, [](const User& u, const Totals&) { return u.getWorkoutCount(); }},

        // Level
        {"Level 5",  "Bereik level 5",  5,  [](const User& u, const Totals&) { return u.getLevel(); }},
        {"Level 10", "Bereik level 10", 10, [](const User& u, const Totals&) { return u.getLevel(); }},
        {"Level 20", "Bereik level 20", 20, [](const User& u, const Totals&) { return u.getLevel(); }},

        // Streak
        {"4 week streak",  "Train 4 weken op rij",  4,  [](const User& u, const Totals&) { return u.getStreak(); }},
        {"12 week streak", "Train 12 weken op rij", 12, [](const User& u, const Totals&) { return u.getStreak(); }},
        {"26 week streak", "Train 26 weken op rij", 26, [](const User& u, const Totals&) { return u.getStreak(); }},

        // Sets, herhalingen en gewicht
        {"100 sets",       "Voltooi 100 sets",                    100,    [](const User&, const Totals& t) { return t.sets; }},
        {"500 sets",       "Voltooi 500 sets",                    500,    [](const User&, const Totals& t) { return t.sets; }},
        {"1000 reps",      "Doe in totaal 1000 herhalingen",      1000,   [](const User&, const Totals& t) { return t.reps; }},
        {"10 ton",         "Til in totaal 10.000 kg",             10000,  [](const User&, const Totals& t) { return static_cast<int>(t.volumeKg); }},
        {"100 ton",        "Til in totaal 100.000 kg",            100000, [](const User&, const Totals& t) { return static_cast<int>(t.volumeKg); }},
        {"100 kg club",    "Doe een set met minstens 100 kg",     100,    [](const User&, const Totals& t) { return static_cast<int>(t.heaviestKg); }},

        // Afwisseling
        {"Ontdekker",      "Doe 10 verschillende oefeningen",     10, [](const User&, const Totals& t) { return static_cast<int>(t.exercises.size()); }},
        {"Allrounder",     "Doe 25 verschillende oefeningen",     25, [](const User&, const Totals& t) { return static_cast<int>(t.exercises.size()); }},
        {"Hele lichaam",   "Train 8 verschillende spiergroepen",  8,  [](const User&, const Totals& t) { return static_cast<int>(t.categories.size()); }},
        {"Volle sessie",   "Doe 5 workouts met 5+ oefeningen",    5,  [](const User&, const Totals& t) { return t.bigWorkouts; }},

        // Herstel
        {"Flexibel",       "Voltooi 20 sets stretchen",           20, [](const User&, const Totals& t) { return t.stretchSets; }},
        {"Blessurevrij",   "Voltooi 20 sets fysio-oefeningen",    20, [](const User&, const Totals& t) { return t.physioSets; }},

        // Planning
        {"Weekendstrijder", "Train 10 keer in het weekend",       10, [](const User&, const Totals& t) { return t.weekendWorkouts; }},

        // Kracht. 1000 lbs = 454 kg: je zwaarste set squat, bankdrukken en deadlift opgeteld.
        {"The 1000 Club",  "Squat + bench + deadlift samen 454 kg (1000 lbs)", 454, [](const User&, const Totals& t) { return static_cast<int>(t.squatKg + t.benchKg + t.deadliftKg); }},
        {"Bench 100",      "Bankdruk 100 kg",                     100, [](const User&, const Totals& t) { return static_cast<int>(t.benchKg); }},
        {"Squat 140",      "Squat 140 kg",                        140, [](const User&, const Totals& t) { return static_cast<int>(t.squatKg); }},
        {"Deadlift 180",   "Deadlift 180 kg",                     180, [](const User&, const Totals& t) { return static_cast<int>(t.deadliftKg); }},
        {"Eigen gewicht",  "Bankdruk 100% van je lichaamsgewicht", 100, [](const User& u, const Totals& t) { return percentOfBodyWeight(t.benchKg, u); }},
        {"Dubbel gewicht", "Deadlift 200% van je lichaamsgewicht", 200, [](const User& u, const Totals& t) { return percentOfBodyWeight(t.deadliftKg, u); }},
        {"Optrekkoning",   "Doe 100 pull ups of chin ups",        100, [](const User&, const Totals& t) { return t.pullUpReps; }},
        {"Push-up machine", "Doe 500 push ups",                   500, [](const User&, const Totals& t) { return t.pushUpReps; }},

        // Cardio
        {"Marathon",       "Leg in totaal 42 km cardio af",       42,  [](const User&, const Totals& t) { return static_cast<int>(t.cardioKm); }},
        {"500 km",         "Leg in totaal 500 km cardio af",      500, [](const User&, const Totals& t) { return static_cast<int>(t.cardioKm); }},
        {"Cardiobeest",    "Doe in totaal 600 minuten cardio",    600, [](const User&, const Totals& t) { return t.cardioMinutes; }},

        // Lange termijn
        {"1000 ton",       "Til in totaal 1.000.000 kg",          1000000, [](const User&, const Totals& t) { return static_cast<int>(t.volumeKg); }},
        {"Level 50",       "Bereik level 50",                     50,  [](const User& u, const Totals&) { return u.getLevel(); }},
        {"52 week streak", "Train 52 weken (een jaar) op rij",    52,  [](const User& u, const Totals&) { return u.getStreak(); }}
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
    const Totals totals = computeTotals(user);   // één keer rekenen voor alle regels

    std::vector<AchievementStatus> result;
    for (const Rule& rule : rules())
    {
        const int current = std::min(rule.progress(user, totals), rule.target);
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
