#ifndef EXERCISESEARCHDIALOG_H
#define EXERCISESEARCHDIALOG_H

#include <QDialog>
#include <vector>
#include <QString>
#include <QStringList>

#include "ExerciseDefinition.h"

class QLineEdit;
class QComboBox;
class QListWidget;
class QListWidgetItem;
class QPushButton;
class QLabel;

namespace fq
{
class BodyMapWidget;
}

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
    // De gekozen oefeningen zijn private. Het hoofdscherm leest ze alleen via deze getter,
    // in de volgorde waarin je ze aanvinkte.
    QStringList selectedExercises() const;
private slots:
    void updateList();
    void onChoose();
    void showDescription(const QString& name);
    void onItemChanged(QListWidgetItem* item);   // vinkje gezet of weggehaald
private:
    QLineEdit* searchEdit;
    QComboBox* typeCombo;       // kracht, fysio, stretchen of cardio
    QComboBox* categoryCombo;
    QListWidget* resultList;
    std::vector<ExerciseDefinition> definitions;
    QPushButton* chooseButton;
    QLabel* descriptionLabel;
    BodyMapWidget* preview;   // klein lichaam met de spieren van de geselecteerde oefening
    QStringList chosen;   // aangevinkt, blijft bewaard als je zoekt of filtert
};
}
#endif // EXERCISESEARCHDIALOG_H