#ifndef CARDIOBLOCKWIDGET_H
#define CARDIOBLOCKWIDGET_H

#include <QString>
#include <QWidget>
#include <memory>

class QCheckBox;
class QDoubleSpinBox;
class QSpinBox;

namespace fq
{
class CardioExercise;
class ExerciseDefinition;

// Vereiste 51: useful Qt class (self made)
// Blok op het workoutscherm voor een cardio-oefening. In plaats van sets vul je minuten, afstand
// en (als je die weet) je gemiddelde hartslag in. Met het vinkje geef je aan dat je klaar bent.
class CardioBlockWidget : public QWidget
{
    Q_OBJECT

public:
    // Vereiste 30: default values in function definition
    // showIncline staat standaard uit: alleen loopbandoefeningen krijgen een veld voor de helling.
    explicit CardioBlockWidget(const QString& exerciseName, bool showIncline = false, QWidget* parent = nullptr);

    QString exerciseName() const;
    bool isDone() const;   // true als het vinkje aan staat en er minuten zijn ingevuld

    // Maakt de CardioExercise met de ingevulde waarden
    std::shared_ptr<CardioExercise> createExercise(std::shared_ptr<const ExerciseDefinition> definition) const;

signals:
    void changed();
    void removeRequested();   // knop "Verwijderen": het workoutscherm haalt het blok weg

private:
    QString name;
    QSpinBox* minutesEdit;
    QDoubleSpinBox* distanceEdit;
    QSpinBox* heartRateEdit;
    QDoubleSpinBox* inclineEdit;   // alleen zichtbaar bij de loopband
    QCheckBox* doneBox;
};
}

#endif // CARDIOBLOCKWIDGET_H
