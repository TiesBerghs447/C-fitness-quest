#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <memory>

namespace fq
{
class Workout;

class User
{
private:
    // Vereiste 31: useful member variabel
    // De velden zijn de gegevens van één account en de voortgang (level, xp, streak).
    // Vereiste 3: useful and correct encapsulation (explain why)
    // Alles is private: alleen User bepaalt hoe het wachtwoord wordt opgeslagen. Buiten de klasse
    // kan niemand het gewone wachtwoord lezen, alleen de hash, en de level- en xp-regels
    // staan op één plek (addXP en levelUp).
    // Vereiste 44: useful string class usage (c++ functionality)
    // username, passwordHash en salt zijn std::string: de lengte groeit vanzelf mee, en vergelijken
    // (==) en samenvoegen (salt + password in hashPassword) kan zonder C-tekenarrays.
    std::string username;
    std::string passwordHash;
    std::string salt;

    double weight;
    double height;

    int level;
    int xp;
    int streak;

    // Vereiste 39: at least 4 useful const references for functions
    // getWorkouts() geeft een const referentie terug: de aanroeper kan de lijst lezen maar niet
    // aanpassen, en de hele vector wordt niet gekopieerd.
    std::vector<std::shared_ptr<Workout>> workouts;

public:
    User();

    // Nieuw account: het wachtwoord wordt gehasht
    User(const std::string& username,
         const std::string& password,
         double weight, double height);

    // Account terugladen: hash en salt zijn al berekend
    User(const std::string& username,
         const std::string& passwordHash,
         const std::string& salt,
         double weight, double height);

    bool checkPassword(const std::string& password) const;

    std::string getUsername() const;
    std::string getPasswordHash() const;
    std::string getSalt() const;

    double getWeight() const;
    double getHeight() const;

    int getLevel() const;
    int getXP() const;
    int getStreak() const;

    const std::vector<std::shared_ptr<Workout>>& getWorkouts() const;

    // Vereiste 28: useful usage of "this" (if the code does not work without it)
    // De parameter heet net als het veld. Zonder this-> zou de parameter aan zichzelf worden
    // toegewezen en blijft het veld ongewijzigd.
    void setUsername(const std::string& username);

    // Vereiste 32: useful getters and setters for member variables
    // De getters zijn const. Er is geen getPassword: het wachtwoord wordt alleen via setPassword
    // gewijzigd (dat opnieuw hasht) en via checkPassword gecontroleerd.
    void setPassword(const std::string& password);

    void setWeight(double weight);
    void setHeight(double height);

    void setStreak(int streak);

    void addWorkout(std::shared_ptr<Workout> workout);

    int getWorkoutCount() const;

    void addXP(int amount);
    void levelUp();

    // Vereiste 12: no globals, but statics if needed
    // De hashfunctie heeft geen User-object nodig. Als static functie hoort hij bij de klasse
    // zonder dat er een globale functie nodig is.
    static std::string hashPassword(const std::string& password, const std::string& salt);
};
}

#endif // USER_H