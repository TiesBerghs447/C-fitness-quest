#ifndef ACHIEVEMENTS_H
#define ACHIEVEMENTS_H

#include <string>
#include <vector>
#include "User.h"

namespace fq
{
// Eén achievement met de uitleg en of de gebruiker hem al heeft
struct AchievementStatus
{
    std::string name;
    std::string description;
    bool unlocked;
    int current;   // hoe ver de gebruiker is, bijvoorbeeld 8 workouts
    int target;    // wat nodig is, bijvoorbeeld 10 workouts
};

class Achievements
{
public:
    // Geeft de namen van alle achievements die deze gebruiker al heeft gehaald.
    static std::vector<std::string> getUnlocked(const User& user);

    // Geeft alle achievements, gehaald of niet, in vaste volgorde (voor de achievementspagina).
    static std::vector<AchievementStatus> getAll(const User& user);

    // De nog niet gehaalde achievements waar de gebruiker het dichtst bij is (hoogste percentage eerst).
    static std::vector<AchievementStatus> getAlmostDone(const User& user, std::size_t maxCount = 3);
};
}

#endif // ACHIEVEMENTS_H
