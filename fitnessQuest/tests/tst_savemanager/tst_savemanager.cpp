#include <QtTest>
#include <QTemporaryDir>
#include <stdexcept>
#include "SaveManager.h"

class TstSaveManager : public QObject
{
    Q_OBJECT
private slots:
    void savedUsersComeBackAfterLoading();
    void missingFileReturnsFalse();
    void corruptFileThrows();
};

// Opslaan en daarna laden moet dezelfde gebruiker teruggeven, en het wachtwoord moet nog werken.
void TstSaveManager::savedUsersComeBackAfterLoading()
{
    QTemporaryDir dir;   // tijdelijke map: wordt vanzelf weggegooid, dus je echte data blijft heel
    QString path = dir.filePath("users.json");

    std::vector<std::unique_ptr<fq::User>> original;
    original.push_back(std::make_unique<fq::User>("ties", "geheim", 80.0, 180.0));
    original[0]->setLevel(3);
    original[0]->setXP(42);
    original[0]->setStreak(5);

    QVERIFY(fq::SaveManager::saveUsers(original, path));

    std::vector<std::unique_ptr<fq::User>> loaded;
    QVERIFY(fq::SaveManager::loadUsers(loaded, path));

    QCOMPARE(loaded.size(), std::size_t(1));
    QCOMPARE(loaded[0]->getUsername(), std::string("ties"));
    QCOMPARE(loaded[0]->getWeight(), 80.0);
    QCOMPARE(loaded[0]->getLevel(), 3);
    QCOMPARE(loaded[0]->getXP(), 42);
    QCOMPARE(loaded[0]->getStreak(), 5);
    QVERIFY(loaded[0]->checkPassword("geheim"));
    QVERIFY(!loaded[0]->checkPassword("fout"));
}

// Eerste keer starten: er is nog geen bestand. Dat is geen fout, loadUsers geeft false.
void TstSaveManager::missingFileReturnsFalse()
{
    QTemporaryDir dir;
    std::vector<std::unique_ptr<fq::User>> users;
    QVERIFY(!fq::SaveManager::loadUsers(users, dir.filePath("bestaat_niet.json")));
}

// Een bestand met rommel erin moet een uitzondering geven (vereiste 48), geen crash.
void TstSaveManager::corruptFileThrows()
{
    QTemporaryDir dir;
    QString path = dir.filePath("kapot.json");
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("dit is geen json");
    file.close();

    std::vector<std::unique_ptr<fq::User>> users;
    QVERIFY_THROWS_EXCEPTION(std::runtime_error, fq::SaveManager::loadUsers(users, path));
}

QTEST_APPLESS_MAIN(TstSaveManager)
#include "tst_savemanager.moc"