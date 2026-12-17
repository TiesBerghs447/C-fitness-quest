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

namespace fq
{
// Eén blok per oefening op het workoutscherm: een titel, een rij per set en een knop "+ set".
class ExerciseBlockWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ExerciseBlockWidget(const QString& exerciseName, QWidget* parent = nullptr);

    QString exerciseName() const;
    std::vector<Set> completedSets() const;   // alleen de afgevinkte sets
    double totalVolume() const;               // som van gewicht x herhalingen van de afgevinkte sets

signals:
    void changed();                           // er is iets aangepast: andere widgets kunnen verversen

private slots:
    void addSetRow();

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
};
}

#endif // EXERCISEBLOCKWIDGET_H