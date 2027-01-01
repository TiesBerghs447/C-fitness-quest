#include "User.h"
#include "Workout.h"

#include <algorithm>

#include <QCryptographicHash>
#include <QByteArray>
#include <QUuid>

namespace fq
{
// Vereiste 21: at least 2 default constructors
// User() maakt een lege gebruiker aan, nodig voor containers en voor een formulier dat
// eerst een object aanmaakt en het daarna invult.
User::User()
    : username(""),
    passwordHash(""),
    salt(""),
    weight(0),
    height(0),
    level(1),
    xp(0),
    streak(0)
{
}

// Vereiste 22: at least 2 parameterized constructors
// Maakt een nieuw account aan. Het wachtwoord wordt meteen gehasht met een nieuwe salt, zodat
// het gewone wachtwoord nooit in het object blijft staan.
// Vereiste 25: member initialization in constructors (the stuff behind a colon)
// De velden krijgen hun waarde in de initialisatielijst achter de ':'.
User::User(const std::string& username,
           const std::string& password,
           double weight, double height)
    : username(username),
    passwordHash(""),
    salt(""),
    weight(weight),
    height(height),
    level(1),
    xp(0),
    streak(0)
{
    salt = QUuid::createUuid().toString().toStdString();
    passwordHash = hashPassword(password, salt);
}

// Vereiste 22: at least 2 parameterized constructors
// Maakt een account aan uit opgeslagen gegevens: de hash en salt zijn al berekend.
User::User(const std::string& username,
           const std::string& passwordHash,
           const std::string& salt,
           double weight, double height)
    : username(username),
    passwordHash(passwordHash),
    salt(salt),
    weight(weight),
    height(height),
    level(1),
    xp(0),
    streak(0)
{
}

bool User::checkPassword(const std::string& password) const
{
    return hashPassword(password, salt) == passwordHash;
}

std::string User::getUsername() const
{
    return username;
}

std::string User::getPasswordHash() const
{
    return passwordHash;
}

std::string User::getSalt() const
{
    return salt;
}

double User::getWeight() const
{
    return weight;
}

double User::getHeight() const
{
    return height;
}

int User::getLevel() const
{
    return level;
}

int User::getXP() const
{
    return xp;
}

int User::getStreak() const
{
    return streak;
}

const std::vector<std::shared_ptr<Workout>>& User::getWorkouts() const
{
    return workouts;
}

void User::setUsername(const std::string& username)
{
    this->username = username;
}

void User::setPassword(const std::string& password)
{
    salt = QUuid::createUuid().toString().toStdString();
    passwordHash = hashPassword(password, salt);
}

void User::setWeight(double weight)
{
    this->weight = weight;
}

void User::setHeight(double height)
{
    this->height = height;
}

void User::setStreak(int streak)
{
    this->streak = streak;
}

// Vereiste 54: solve bug ticket (with pull request or commit message issue link and issue branch)
// Bugfix issue #1: de streak werd nooit bijgewerkt, dus hij bleef 0 en de streak-achievements
// waren niet te halen. Nu telt elke nieuwe workout mee. De streak is het aantal weken op rij
// (maandag t/m zondag) met minstens één workout: de week na de vorige is +1, dezelfde week
// verandert niets, en na een overgeslagen week begint hij weer op 1.
void User::addWorkout(std::shared_ptr<Workout> workout)
{
    if (workouts.empty())
    {
        streak = 1;
    }
    else
    {
        // Beide datums terugzetten naar hun maandag, dan is het verschil een heel aantal weken.
        const auto monday = [](const QDate& date) { return date.addDays(1 - date.dayOfWeek()); };
        const qint64 weeks = monday(workouts.back()->getDate()).daysTo(monday(workout->getDate())) / 7;
        if (weeks == 1)
        {
            ++streak;
        }
        else if (weeks > 1)
        {
            streak = 1;
        }
        // weeks <= 0: dezelfde week (of een oudere workout): niets doen
    }
    workouts.push_back(workout);
}

int User::getWorkoutCount() const
{
    return static_cast<int>(workouts.size());
}

const std::vector<WorkoutPreset>& User::getPresets() const
{
    return presets;
}

void User::savePreset(const WorkoutPreset& preset)
{
    // Vereiste 49: useful usage of a lambda function
    // find_if zoekt met een lambda een preset met dezelfde naam.
    auto existing = std::find_if(presets.begin(), presets.end(), [&preset](const WorkoutPreset& p) {
        return p.getName() == preset.getName();
    });
    if (existing != presets.end())
    {
        *existing = preset;
    }
    else
    {
        presets.push_back(preset);
    }
}

void User::removePreset(const std::string& name)
{
    presets.erase(std::remove_if(presets.begin(), presets.end(),
                                 [&name](const WorkoutPreset& p) { return p.getName() == name; }),
                  presets.end());
}

void User::addXP(int amount)
{
    xp += amount;

    while (xp >= level * 100)
    {
        levelUp();
    }
}

void User::levelUp()
{
    xp -= level * 100;
    level++;
}

std::string User::hashPassword(const std::string& password, const std::string& salt)
{
    QByteArray data = QByteArray::fromStdString(salt + password);
    return QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex().toStdString();
}

void User::setLevel(int level)
{
    this->level = level;
}

void User::setXP(int xp)
{
    this->xp = xp;
}
}