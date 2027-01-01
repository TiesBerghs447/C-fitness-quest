#ifndef EXERCISEBLOCKWIDGET_H
#define EXERCISEBLOCKWIDGET_H

#include <QString>
#include <QWidget>
#include <vector>

#include "Set.h"

class QCheckBox;
class QDoubleSpinBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QVBoxLayout;
class QTimer;

namespace fq
{
// Eén blok per oefening op het workoutscherm: een titel, een rij per set en een knop "+ set".
class ExerciseBlockWidget : public QWidget
{
    Q_OBJECT

public:
    // Vereiste 30: default values in function definition
    // Normaal begint een blok met 1 set; een preset geeft het aantal sets van toen mee.
    explicit ExerciseBlockWidget(const QString& exerciseName, int startSets = 1, QWidget* parent = nullptr);

    QString exerciseName() const;
    int setCount() const;                     // aantal setrijen, ook de niet-afgevinkte
    std::vector<Set> completedSets() const;   // alleen de afgevinkte sets
    double totalVolume() const;               // som van gewicht x herhalingen van de afgevinkte sets

signals:
    void changed();                           // er is iets aangepast: andere widgets kunnen verversen
    void removeRequested();                   // knop "Verwijderen": het workoutscherm haalt het blok weg
    void restStarted(int seconds);
    void restTick(int secondsLeft);
    void restFinished();

private slots:
    void addSetRow();
    void onRestTick();

private:
    struct SetRow
    {
        QWidget* container;
        QDoubleSpinBox* weight;
        QSpinBox* reps;
        QSpinBox* rpe;
        QCheckBox* done;
    };

    QString name;
    QVBoxLayout* rowsLayout;
    std::vector<SetRow> rows;

    QSpinBox* restEdit;     // ingestelde rusttijd in seconden
    QLabel* restLabel;      // toont de aftelling
    QTimer* restTimer;
    int restRemaining = 0;
};
}

#endif // EXERCISEBLOCKWIDGET_H