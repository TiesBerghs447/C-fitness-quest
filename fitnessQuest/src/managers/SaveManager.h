#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H

#include <memory>
#include <vector>
#include <QString>
#include "User.h"

namespace fq
{
// Vereiste 12: no globals, but statics if needed
// SaveManager heeft geen eigen gegevens nodig: de functies zijn static en horen bij de klasse.
// Er is geen globale variabele of globaal object en geen SaveManager-object nodig.
class SaveManager
{
public:
    static bool saveUsers(const std::vector<std::unique_ptr<User>>& users, const QString& filePath);
    static bool loadUsers(std::vector<std::unique_ptr<User>>& users, const QString& filePath);
    static QString backupDamagedFile(const QString& filePath);
};
}

#endif // SAVEMANAGER_H