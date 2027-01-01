#include "UserManager.h"
#include "SaveManager.h"

#include <algorithm>

namespace fq
{
UserManager::UserManager(QObject* parent)
    : QObject(parent), currentUser(nullptr)
{
}

// Vereiste 46: useful usage of nullptr
// findUser geeft nullptr terug als er geen gebruiker met die naam bestaat. De aanroeper
// controleert daarop (if (user == nullptr)) voordat hij de gebruiker gebruikt, zodat er nooit
// met een ongeldige pointer wordt gewerkt. currentUser is ook nullptr zolang niemand inlogt.
User* UserManager::findUser(const std::string& username) const
{
    for (const auto& user : users)
    {
        if (user->getUsername() == username)
        {
            return user.get();
        }
    }
    return nullptr;
}

User* UserManager::getCurrentUser() const
{
    return currentUser;
}

// Vereiste 40: 2 useful and correct smart pointers
// users bezit elke User via een unique_ptr: precies één eigenaar, en zodra UserManager
// verdwijnt worden alle accounts vanzelf opgeruimd. currentUser is een gewone pointer
// omdat hij alleen kijkt en niets bezit.
// Vereiste 41: dynamic memory allocation (new)
// Een User wordt met new op de heap aangemaakt zodat hij blijft bestaan buiten deze functie.
bool UserManager::registerUser(const std::string& username, const std::string& password,
                               double weight, double height)
{
    if (username.empty() || password.empty() || findUser(username) != nullptr)
    {
        return false;
    }
    users.push_back(std::unique_ptr<User>(new User(username, password, weight, height)));
    return true;
}

// Vereiste 52: useful usage of signals/slots
// Na een geslaagde login stuurt UserManager het signaal userLoggedIn. De UI koppelt daar een
// slot aan en ververst zichzelf, zonder dat UserManager de UI hoeft te kennen.
// Vereiste 46: useful usage of nullptr
// findUser geeft nullptr terug als de naam niet bestaat. Daarop wordt gecontroleerd vóór
// user-> wordt gebruikt, zodat er nooit met een ongeldige pointer wordt gewerkt.
bool UserManager::login(const std::string& username, const std::string& password)
{
    // Zoek de gebruiker: een pointer naar het account, of nullptr als de naam niet bestaat.
    User* user = findUser(username);

    // Naam onbekend (nullptr) of wachtwoord fout: inloggen mislukt. De || stopt bij nullptr,
    // dus checkPassword wordt dan nooit op een lege pointer aangeroepen.
    if (user == nullptr || !user->checkPassword(password))
    {
        return false;
    }

    // Alles klopt: onthoud wie er is ingelogd en laat de UI het weten via het signaal.
    currentUser = user;
    emit userLoggedIn(QString::fromStdString(username));
    return true;
}

// Vereiste 52: useful usage of signals/slots
// logout stuurt userLoggedOut, zodat de UI terug kan naar het inlogscherm.
void UserManager::logout()
{
    currentUser = nullptr;
    emit userLoggedOut();
}

// De unique_ptr uit de vector halen ruimt de User (met al zijn workouts) meteen op.
bool UserManager::removeCurrentUser()
{
    if (currentUser == nullptr)
    {
        return false;
    }
    users.erase(std::remove_if(users.begin(), users.end(),
                               [this](const std::unique_ptr<User>& user) { return user.get() == currentUser; }),
                users.end());
    logout();   // zet currentUser op nullptr, dus nergens blijft een losse pointer achter
    return true;
}

bool UserManager::saveToFile(const QString& filePath) const
{
    return SaveManager::saveUsers(users, filePath);
}

bool UserManager::loadFromFile(const QString& filePath)
{
    currentUser = nullptr;   // laden maakt users leeg: de oude pointer zou dan ongeldig zijn
    return SaveManager::loadUsers(users, filePath);
}
}