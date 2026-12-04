#include "UserManager.h"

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
}