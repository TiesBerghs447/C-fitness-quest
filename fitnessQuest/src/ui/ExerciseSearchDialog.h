#ifndef EXERCISESEARCHDIALOG_H
#define EXERCISESEARCHDIALOG_H

#include <QDialog>
#include <vector>
#include <QString>

#include "ExerciseDefinition.h"

class QLineEdit;
class QComboBox;
class QListWidget;
class QPushButton;
class QLabel;

namespace fq
{
// Vereiste 51: useful Qt class (self made)
// Eigen venster om een oefening te zoeken. Het erft van QDialog, dus het is een los venster dat
// blijft staan tot de gebruiker een keuze maakt of het sluit.
class ExerciseSearchDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ExerciseSearchDialog(QWidget* parent = nullptr);
    // Vereiste 32: useful getters and setters for member variables
    // De gekozen oefening is private. Het hoofdscherm leest hem alleen via deze getter.
    QString selectedExercise() const;
private slots:
    void updateList();
    void onChoose();
    void showDescription(const QString& name);
private:
    QLineEdit* searchEdit;
    QComboBox* typeCombo;       // kracht, fysio, stretchen of cardio
    QComboBox* categoryCombo;
    QListWidget* resultList;
    std::vector<ExerciseDefinition> definitions;
    QPushButton* chooseButton;
    QLabel* descriptionLabel;
    QString chosen;
};
}
#endif // EXERCISESEARCHDIALOG_H