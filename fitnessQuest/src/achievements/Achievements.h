#ifndef ACHIEVEMENTS_H
#define ACHIEVEMENTS_H

#include <string>
#include <vector>
#include "User.h"

namespace fq
{
class Achievements
{
public:
    // Geeft de namen van alle achievements die deze gebruiker al heeft gehaald.
    static std::vector<std::string> getUnlocked(const User& user);
};
}

#endif // ACHIEVEMENTS_H