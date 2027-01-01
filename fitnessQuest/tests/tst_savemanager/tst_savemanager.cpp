#include <QtTest>
#include <QTemporaryDir>
#include <stdexcept>
#include <memory>

#include "Workout.h"
#include "StrengthExercise.h"
#include "CardioExercise.h"
#include "ExerciseDatabase.h"
#include "SaveManager.h"

class TstSaveManager : public QObject
{
    Q_OBJECT
private slots:
    void savedUsersComeBackAfterLoading();
    void missingFileReturnsFalse();
    void corruptFileThrows();
    void damagedFileIsKeptAsBackup();
    void savedWorkoutsComeBackAfterLoading();
    void savedCardioComesBackAfterLoading();
    void savedPresetsComeBackAfterLoading();
    void savedThemeComesBackAfterLoading();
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
    // Twee weken op rij: de streak wordt bij het laden opnieuw uit de workouts berekend (issue #1).
    original[0]->addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 1)));
    original[0]->addWorkout(std::make_shared<fq::Workout>(QDate(2026, 12, 8)));

    QVERIFY(fq::SaveManager::saveUsers(original, path));

    std::vector<std::unique_ptr<fq::User>> loaded;
    QVERIFY(fq::SaveManager::loadUsers(loaded, path));

    QCOMPARE(loaded.size(), std::size_t(1));
    QCOMPARE(loaded[0]->getUsername(), std::string("ties"));
    QCOMPARE(loaded[0]->getWeight(), 80.0);
    QCOMPARE(loaded[0]->getLevel(), 3);
    QCOMPARE(loaded[0]->getXP(), 42);
    QCOMPARE(loaded[0]->getStreak(), 2);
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

// Roundtrip: een gebruiker met een workout wordt opgeslagen en teruggeladen. Datum, oefening en set
// moeten daarna nog hetzelfde zijn. Dit test workoutToJson en workoutFromJson samen.
void TstSaveManager::savedWorkoutsComeBackAfterLoading()
{
    QTemporaryDir dir;
    QString path = dir.filePath("users.json");

    // Opbouwen van binnen naar buiten: set, oefening, workout, gebruiker.
    auto exercise = std::make_shared<fq::StrengthExercise>(
        std::make_shared<const fq::ExerciseDefinition>(fq::ExerciseDatabase::createBenchPress()));
    exercise->addSet(fq::Set(80.0, 10, 8));

    auto workout = std::make_shared<fq::Workout>(QDate(2026, 12, 16));
    workout->addExercise(exercise);

    std::vector<std::unique_ptr<fq::User>> original;
    original.push_back(std::make_unique<fq::User>("ties", "geheim", 80.0, 180.0));
    original[0]->addWorkout(workout);

    QVERIFY(fq::SaveManager::saveUsers(original, path));

    std::vector<std::unique_ptr<fq::User>> loaded;
    QVERIFY(fq::SaveManager::loadUsers(loaded, path));

    QCOMPARE(loaded.size(), std::size_t(1));
    QCOMPARE(loaded[0]->getWorkoutCount(), 1);

    auto loadedWorkout = loaded[0]->getWorkouts()[0];
    QCOMPARE(loadedWorkout->getDate(), QDate(2026, 12, 16));
    QCOMPARE(loadedWorkout->getExerciseCount(), 1);

    // De oefening in de workout is een Exercise. Voor de sets hebben we een StrengthExercise nodig,
    // dus we zetten hem om. Is het geen StrengthExercise, dan geeft de cast nullptr en faalt de test.
    auto loadedExercise = std::dynamic_pointer_cast<fq::StrengthExercise>(loadedWorkout->getExercises()[0]);
    QVERIFY(loadedExercise != nullptr);
    QCOMPARE(loadedExercise->getName(), std::string("Bench Press"));

    const std::vector<fq::Set>& sets = loadedExercise->getSets();
    QCOMPARE(sets.size(), std::size_t(1));
    QVERIFY(sets[0] == fq::Set(80.0, 10, 8));
}

// Een cardio-oefening moet na opslaan en laden weer een CardioExercise zijn, met dezelfde
// duur, afstand, hartslag en helling.
void TstSaveManager::savedCardioComesBackAfterLoading()
{
    QTemporaryDir dir;
    QString path = dir.filePath("users.json");

    fq::ExerciseDefinition runDefinition;
    for (const fq::ExerciseDefinition& definition : fq::ExerciseDatabase::getAllExercises())
    {
        if (definition.getName() == "Treadmill Run")
        {
            runDefinition = definition;
        }
    }
    QCOMPARE(runDefinition.getName(), std::string("Treadmill Run"));

    auto run = std::make_shared<fq::CardioExercise>(
        std::make_shared<const fq::ExerciseDefinition>(runDefinition), 30, 5.25, 150, 8.5);
    auto workout = std::make_shared<fq::Workout>(QDate(2026, 12, 17));
    workout->addExercise(run);

    std::vector<std::unique_ptr<fq::User>> original;
    original.push_back(std::make_unique<fq::User>("ties", "geheim", 80.0, 180.0));
    original[0]->addWorkout(workout);
    QVERIFY(fq::SaveManager::saveUsers(original, path));

    std::vector<std::unique_ptr<fq::User>> loaded;
    QVERIFY(fq::SaveManager::loadUsers(loaded, path));

    auto loadedRun = std::dynamic_pointer_cast<fq::CardioExercise>(loaded[0]->getWorkouts()[0]->getExercises()[0]);
    QVERIFY(loadedRun != nullptr);
    QCOMPARE(loadedRun->getName(), std::string("Treadmill Run"));
    QCOMPARE(loadedRun->getDurationMinutes(), 30);
    QCOMPARE(loadedRun->getDistanceKm(), 5.25);
    QCOMPARE(static_cast<int>(loadedRun->getAvgHeartRate()), 150);
    QCOMPARE(loadedRun->getInclinePercent(), 8.5);
}

// Een preset bewaart namen en het aantal sets, in vaste volgorde: na laden moet alles gelijk zijn.
void TstSaveManager::savedPresetsComeBackAfterLoading()
{
    QTemporaryDir dir;
    QString path = dir.filePath("users.json");

    std::vector<std::unique_ptr<fq::User>> original;
    original.push_back(std::make_unique<fq::User>("ties", "geheim", 80.0, 180.0));
    original[0]->savePreset(fq::WorkoutPreset("Push", std::vector<fq::WorkoutPreset::Item>{
        {"Bench Press", 3}, {"Overhead Press", 4}, {"Treadmill Run", 1}}));
    original[0]->savePreset(fq::WorkoutPreset("Benen", {{"Squat", 5}}));
    QVERIFY(fq::SaveManager::saveUsers(original, path));

    std::vector<std::unique_ptr<fq::User>> loaded;
    QVERIFY(fq::SaveManager::loadUsers(loaded, path));

    const auto& presets = loaded[0]->getPresets();
    QCOMPARE(presets.size(), std::size_t(2));
    QCOMPARE(presets[0].getName(), std::string("Push"));
    const auto& items = presets[0].getItems();
    QCOMPARE(items.size(), std::size_t(3));
    QCOMPARE(items[0].exercise, std::string("Bench Press"));
    QCOMPARE(items[0].sets, 3);
    QCOMPARE(items[1].exercise, std::string("Overhead Press"));
    QCOMPARE(items[1].sets, 4);
    QCOMPARE(items[2].exercise, std::string("Treadmill Run"));
    QCOMPARE(presets[1].getName(), std::string("Benen"));
}

// Het gekozen thema hoort bij de gebruiker en moet na opnieuw opstarten terug zijn.
void TstSaveManager::savedThemeComesBackAfterLoading()
{
    QTemporaryDir dir;
    QString path = dir.filePath("users.json");

    std::vector<std::unique_ptr<fq::User>> original;
    original.push_back(std::make_unique<fq::User>("ties", "geheim", 80.0, 180.0));
    original.push_back(std::make_unique<fq::User>("joppe", "geheim", 75.0, 178.0));
    original[0]->setTheme("glass");
    QVERIFY(fq::SaveManager::saveUsers(original, path));

    std::vector<std::unique_ptr<fq::User>> loaded;
    QVERIFY(fq::SaveManager::loadUsers(loaded, path));
    QCOMPARE(loaded[0]->getTheme(), std::string("glass"));
    QCOMPARE(loaded[1]->getTheme(), std::string(""));   // niets gekozen: standaardthema
}

// Issue #3: een beschadigd bestand moet een nieuwe naam krijgen, zodat opslaan het niet overschrijft.
void TstSaveManager::damagedFileIsKeptAsBackup()
{
    QTemporaryDir dir;
    QString path = dir.filePath("users.json");
    {
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("[{\"username\": \"ties\"");   // laatste ] ontbreekt
    }

    QString backup = fq::SaveManager::backupDamagedFile(path);

    QVERIFY(!backup.isEmpty());
    QVERIFY(backup.endsWith(".damaged"));
    QVERIFY(!QFile::exists(path));               // de plek is vrij voor een nieuw bestand
    QFile kept(backup);
    QVERIFY(kept.open(QIODevice::ReadOnly));
    QCOMPARE(kept.readAll(), QByteArray("[{\"username\": \"ties\""));   // inhoud onveranderd
}

QTEST_APPLESS_MAIN(TstSaveManager)
#include "tst_savemanager.moc"