#include "SaveManager.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <stdexcept>

namespace fq
{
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
        user->setStreak(object["streak"].toInt());
        users.push_back(std::move(user));
    }
    return true;
}
}