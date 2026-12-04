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
class UserManager : public QObject
{
    Q_OBJECT
private:
    std::vector<std::unique_ptr<User>> users;
    User* currentUser;   // wijst naar een gebruiker in users, of nullptr als niemand is ingelogd

public:
    explicit UserManager(QObject* parent = nullptr);

    bool registerUser(const std::string& username, const std::string& password,
                      double weight, double height);
    bool login(const std::string& username, const std::string& password);
    void logout();

    User* findUser(const std::string& username) const;
    User* getCurrentUser() const;

signals:
    void userLoggedIn(const QString& username);
    void userLoggedOut();
};
}

#endif // USERMANAGER_H