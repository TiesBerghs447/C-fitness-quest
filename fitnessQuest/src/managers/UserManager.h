#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <QObject>
#include <QString>
#include <memory>
#include <string>
#include <vector>
#include "User.h"

namespace fq
{

// Vereiste 51: useful Qt class (self made)
// UserManager erft van QObject en is een eigen Qt-klasse met Q_OBJECT, signalen en een parent.
// Zo kan de UI via signalen reageren op in- en uitloggen.
class UserManager : public QObject
{
    Q_OBJECT
private:
    // Vereiste 40: 2 useful and correct smart pointers
    // unique_ptr<User>: de UserManager is de enige eigenaar van elke gebruiker. Verdwijnt de manager,
    // dan worden alle gebruikers vanzelf opgeruimd. Zo is een handmatige delete niet nodig.
    std::vector<std::unique_ptr<User>> users;
    User* currentUser;   // wijst naar een gebruiker in users, of nullptr als niemand is ingelogd

public:
    explicit UserManager(QObject* parent = nullptr);

    bool registerUser(const std::string& username, const std::string& password,
                      double weight, double height);
    bool login(const std::string& username, const std::string& password);
    void logout();
    bool removeCurrentUser();   // account definitief wissen en uitloggen; false als niemand is ingelogd

    User* findUser(const std::string& username) const;
    User* getCurrentUser() const;

    bool saveToFile(const QString& filePath) const;
    bool loadFromFile(const QString& filePath);

signals:
    void userLoggedIn(const QString& username);
    void userLoggedOut();
};
}

#endif // USERMANAGER_H