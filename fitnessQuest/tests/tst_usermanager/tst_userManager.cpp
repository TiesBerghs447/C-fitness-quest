#include <QtTest>
#include <QSignalSpy>
#include "UserManager.h"

class TstUserManager : public QObject
{
    Q_OBJECT
private slots:
    void registerAddsUser();
    void registerRejectsDuplicateAndEmptyNames();
    void findUserReturnsNullptrWhenUnknown();
    void loginWithCorrectPasswordEmitsSignal();
    void loginWithWrongPasswordFailsWithoutSignal();
    void logoutClearsCurrentUserAndEmitsSignal();
    void removeCurrentUserDeletesOnlyThatAccount();
};

void TstUserManager::registerAddsUser()
{
    fq::UserManager manager;
    QVERIFY(manager.registerUser("ties", "geheim", 80.0, 180.0));
    QVERIFY(manager.findUser("ties") != nullptr);
}

void TstUserManager::registerRejectsDuplicateAndEmptyNames()
{
    fq::UserManager manager;
    QVERIFY(manager.registerUser("ties", "geheim", 80.0, 180.0));
    QVERIFY(!manager.registerUser("ties", "ander", 70.0, 170.0));   // dubbele naam
    QVERIFY(!manager.registerUser("", "geheim", 70.0, 170.0));      // lege naam
    QVERIFY(!manager.registerUser("anna", "", 70.0, 170.0));        // leeg wachtwoord
}

void TstUserManager::findUserReturnsNullptrWhenUnknown()
{
    fq::UserManager manager;
    QVERIFY(manager.findUser("niemand") == nullptr);
}

void TstUserManager::loginWithCorrectPasswordEmitsSignal()
{
    fq::UserManager manager;
    manager.registerUser("ties", "geheim", 80.0, 180.0);
    QSignalSpy spy(&manager, &fq::UserManager::userLoggedIn);

    QVERIFY(manager.login("ties", "geheim"));

    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.at(0).at(0).toString(), QString("ties"));
    QVERIFY(manager.getCurrentUser() != nullptr);
    QCOMPARE(manager.getCurrentUser()->getUsername(), std::string("ties"));
}

void TstUserManager::loginWithWrongPasswordFailsWithoutSignal()
{
    fq::UserManager manager;
    manager.registerUser("ties", "geheim", 80.0, 180.0);
    QSignalSpy spy(&manager, &fq::UserManager::userLoggedIn);

    QVERIFY(!manager.login("ties", "fout"));
    QVERIFY(!manager.login("onbekend", "geheim"));

    QCOMPARE(spy.count(), 0);
    QVERIFY(manager.getCurrentUser() == nullptr);
}

void TstUserManager::logoutClearsCurrentUserAndEmitsSignal()
{
    fq::UserManager manager;
    manager.registerUser("ties", "geheim", 80.0, 180.0);
    manager.login("ties", "geheim");
    QSignalSpy spy(&manager, &fq::UserManager::userLoggedOut);

    manager.logout();

    QCOMPARE(spy.count(), 1);
    QVERIFY(manager.getCurrentUser() == nullptr);
}

void TstUserManager::removeCurrentUserDeletesOnlyThatAccount()
{
    fq::UserManager manager;
    manager.registerUser("ties", "geheim", 80.0, 180.0);
    manager.registerUser("anna", "geheim", 60.0, 170.0);
    QVERIFY(!manager.removeCurrentUser());   // niemand ingelogd: niets wissen
    manager.login("ties", "geheim");

    QVERIFY(manager.removeCurrentUser());

    QVERIFY(manager.findUser("ties") == nullptr);
    QVERIFY(manager.findUser("anna") != nullptr);
    QVERIFY(manager.getCurrentUser() == nullptr);
}

QTEST_APPLESS_MAIN(TstUserManager)
#include "tst_usermanager.moc"