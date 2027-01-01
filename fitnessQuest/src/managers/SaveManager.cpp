#include "SaveManager.h"

#include <QDateTime>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <stdexcept>
#include <QDate>

#include "ExerciseDatabase.h"
#include "StrengthExercise.h"
#include "CardioExercise.h"
#include "Workout.h"

namespace fq
{
// Vereiste 12: no globals, but statics if needed
// Deze twee hulpfuncties staan in een naamloze namespace: ze zijn alleen zichtbaar in dit bestand,
// zonder dat ze een globale functie zijn voor de rest van het programma.
namespace
{
QJsonObject workoutToJson(const Workout& workout)
{
    QJsonArray exercisesArray;
    for (const auto& exercise : workout.getExercises())
    {
        // Vereiste 27: useful proven (dynamic) polymorphism
        // De workout bevat Exercise-pointers. dynamic_cast controleert tijdens het draaien of het
        // echt een StrengthExercise is (dan heeft hij sets). Bij een andere soort krijgen we nullptr.
        const auto* strength = dynamic_cast<const StrengthExercise*>(exercise.get());
        if (strength == nullptr)
        {
            // Geen kracht: is het cardio, dan bewaren we duur, afstand en hartslag.
            const auto* cardio = dynamic_cast<const CardioExercise*>(exercise.get());
            if (cardio != nullptr)
            {
                QJsonObject cardioObject;
                cardioObject["name"] = QString::fromStdString(cardio->getName());
                cardioObject["type"] = "cardio";
                cardioObject["minutes"] = cardio->getDurationMinutes();
                cardioObject["distanceKm"] = cardio->getDistanceKm();
                cardioObject["heartRate"] = static_cast<int>(cardio->getAvgHeartRate());
                cardioObject["inclinePercent"] = cardio->getInclinePercent();
                exercisesArray.append(cardioObject);
            }
            continue;
        }

        QJsonArray setsArray;
        for (const Set& set : strength->getSets())
        {
            QJsonObject setObject;
            setObject["weightKg"] = set.getWeightKg();
            setObject["reps"] = static_cast<int>(set.getReps());
            setObject["rpe"] = static_cast<int>(set.getRpe());
            setsArray.append(setObject);
        }

        QJsonObject exerciseObject;
        exerciseObject["name"] = QString::fromStdString(strength->getName());
        exerciseObject["sets"] = setsArray;
        exercisesArray.append(exerciseObject);
    }

    QJsonObject object;
    object["date"] = workout.getDate().toString(Qt::ISODate);
    object["exercises"] = exercisesArray;
    return object;
}

std::shared_ptr<Workout> workoutFromJson(const QJsonObject& object)
{
    auto workout = std::make_shared<Workout>(QDate::fromString(object["date"].toString(), Qt::ISODate));
    const std::vector<ExerciseDefinition> definitions = ExerciseDatabase::getAllExercises();

    for (const QJsonValue& exerciseValue : object["exercises"].toArray())
    {
        QJsonObject exerciseObject = exerciseValue.toObject();
        std::string name = exerciseObject["name"].toString().toStdString();

        // We bewaren alleen de naam van de oefening. Bij het laden zoeken we de definitie weer op in
        // de database, zodat de gegevens (spieren, MET) altijd uit één bron komen.
        for (const ExerciseDefinition& definition : definitions)
        {
            if (definition.getName() != name)
            {
                continue;
            }

            // Oudere bestanden hebben geen "type": dat zijn altijd krachtoefeningen.
            if (exerciseObject["type"].toString() == "cardio")
            {
                workout->addExercise(std::make_shared<CardioExercise>(
                    std::make_shared<const ExerciseDefinition>(definition),
                    exerciseObject["minutes"].toInt(),
                    exerciseObject["distanceKm"].toDouble(),
                    static_cast<std::uint8_t>(exerciseObject["heartRate"].toInt()),
                    exerciseObject["inclinePercent"].toDouble()));
                break;
            }

            auto exercise = std::make_shared<StrengthExercise>(
                std::make_shared<const ExerciseDefinition>(definition));
            for (const QJsonValue& setValue : exerciseObject["sets"].toArray())
            {
                QJsonObject setObject = setValue.toObject();
                exercise->addSet(Set(setObject["weightKg"].toDouble(),
                                     static_cast<std::uint8_t>(setObject["reps"].toInt()),
                                     static_cast<std::uint8_t>(setObject["rpe"].toInt())));
            }
            workout->addExercise(exercise);
            break;
        }
    }
    return workout;
}
}

// Vereiste 43: 2 useful (modern) call-by-references
// users is een const referentie: de lijst wordt niet gekopieerd (unique_ptr kan dat ook niet) en
// saveUsers kan de gebruikers niet per ongeluk aanpassen.
// Vereiste 47: useful usage of (modern) file-I/O
// De gebruikers worden met QJsonDocument omgezet naar JSON en met QFile weggeschreven. Zo blijft
// alles bewaard na het afsluiten. QFile sluit het bestand zelf als het object verdwijnt (RAII).
bool SaveManager::saveUsers(const std::vector<std::unique_ptr<User>>& users, const QString& filePath)
{
    QJsonArray array;

    // Vereiste 38: at least 4 useful const references for variables
    // user is een const referentie naar de unique_ptr: geen kopie (dat kan ook niet bij een
    // unique_ptr) en de lus kan de lijst niet wijzigen.
    for (const auto& user : users)
    {
        QJsonObject object;
        object["username"] = QString::fromStdString(user->getUsername());
        object["passwordHash"] = QString::fromStdString(user->getPasswordHash());
        object["salt"] = QString::fromStdString(user->getSalt());
        object["weight"] = user->getWeight();
        object["height"] = user->getHeight();
        object["level"] = user->getLevel();
        object["xp"] = user->getXP();
        object["streak"] = user->getStreak();
        object["theme"] = QString::fromStdString(user->getTheme());

        QJsonArray workoutsArray;
        for (const auto& workout : user->getWorkouts())
        {
            workoutsArray.append(workoutToJson(*workout));
        }
        object["workouts"] = workoutsArray;

        QJsonArray presetsArray;
        for (const WorkoutPreset& preset : user->getPresets())
        {
            QJsonArray names;
            for (const WorkoutPreset::Item& item : preset.getItems())
            {
                QJsonObject itemObject;
                itemObject["name"] = QString::fromStdString(item.exercise);
                itemObject["sets"] = item.sets;
                names.append(itemObject);
            }
            QJsonObject presetObject;
            presetObject["name"] = QString::fromStdString(preset.getName());
            presetObject["exercises"] = names;
            presetsArray.append(presetObject);
        }
        object["presets"] = presetsArray;

        array.append(object);
    }

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly))
    {
        return false;   // bestand niet te openen (bv. map bestaat niet): de aanroeper meldt dit
    }
    file.write(QJsonDocument(array).toJson());
    return true;
}

// Vereiste 43: 2 useful (modern) call-by-references
// users is een niet-const referentie (uitvoerparameter): loadUsers vult de lijst van de aanroeper
// rechtstreeks, zonder een hele vector terug te hoeven geven of te kopiëren.
// Vereiste 47: useful usage of (modern) file-I/O
// QFile leest het bestand en QJsonDocument zet de tekst terug om naar gebruikers.
// Vereiste 48: useful exception handling
// Een ontbrekend bestand is normaal (eerste keer starten): dan geven we false terug. Een bestand
// dat er wel is maar geen geldige JSON bevat is een echte fout: dan gooien we std::runtime_error,
// zodat de aanroeper (bv. de UI) dit kan opvangen en een melding kan tonen in plaats van te crashen.
bool SaveManager::loadUsers(std::vector<std::unique_ptr<User>>& users, const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
    {
        return false;
    }

    QJsonParseError error;
    QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &error);
    if (error.error != QJsonParseError::NoError || !document.isArray())
    {
        throw std::runtime_error("Opslagbestand is beschadigd");
    }

    users.clear();
    for (const QJsonValue& value : document.array())
    {
        QJsonObject object = value.toObject();

        // Vereiste 40: 2 useful and correct smart pointers
        // make_unique maakt de User en geeft het enige bezit meteen aan een unique_ptr.
        auto user = std::make_unique<User>(
            object["username"].toString().toStdString(),
            object["passwordHash"].toString().toStdString(),
            object["salt"].toString().toStdString(),
            object["weight"].toDouble(),
            object["height"].toDouble());

        user->setLevel(object["level"].toInt(1));
        user->setXP(object["xp"].toInt());
        for (const QJsonValue& workoutValue : object["workouts"].toArray())
        {
            user->addWorkout(workoutFromJson(workoutValue.toObject()));
        }
        // Pas na de workouts: addWorkout() rekent de streak bij, de opgeslagen waarde wint.
        user->setStreak(object["streak"].toInt());
        user->setTheme(object["theme"].toString().toStdString());   // ontbreekt in oude bestanden: leeg = standaard
        // Oudere bestanden hebben geen "presets": dan blijft de lijst gewoon leeg.
        for (const QJsonValue& presetValue : object["presets"].toArray())
        {
            const QJsonObject presetObject = presetValue.toObject();
            std::vector<WorkoutPreset::Item> items;
            for (const QJsonValue& value : presetObject["exercises"].toArray())
            {
                // De eerste versie bewaarde alleen de naam (tekst): dan is het 1 set.
                if (value.isString())
                {
                    items.push_back({value.toString().toStdString(), 1});
                    continue;
                }
                const QJsonObject itemObject = value.toObject();
                items.push_back({itemObject["name"].toString().toStdString(), itemObject["sets"].toInt(1)});
            }
            user->savePreset(WorkoutPreset(presetObject["name"].toString().toStdString(), items));
        }
        users.push_back(std::move(user));
    }
    return true;
}

// Bugfix issue #3: een beschadigd users.json werd bij het volgende opslaan overschreven, waardoor alle
// accounts en workouts weg waren. Nu krijgt het bestand eerst een nieuwe naam (users.json.<datum-tijd>.damaged),
// zodat het nog hersteld kan worden. Geeft de nieuwe naam terug, of een lege QString als hernoemen mislukt.
QString SaveManager::backupDamagedFile(const QString& filePath)
{
    const QString backup = filePath + "."
        + QDateTime::currentDateTime().toString("yyyyMMdd-HHmmss") + ".damaged";
    if (!QFile::rename(filePath, backup))
    {
        return QString();
    }
    return backup;
}
}