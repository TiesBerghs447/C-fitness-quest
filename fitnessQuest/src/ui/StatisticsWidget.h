#ifndef STATISTICSWIDGET_H
#define STATISTICSWIDGET_H

#include <QWidget>
#include <vector>

#include "Workout.h"

class QComboBox;
class QLabel;
class QTableWidget;

namespace fq
{
class User;

// Vereiste 51: useful Qt class (self made)
// Pagina Statistieken: totalen en de belasting per spiergroep in een gekozen periode, met een
// balk per spiergroep en wanneer je hem voor het laatst trainde. Zo zie je welke spieren je
// overslaat. Erft van QWidget.
class StatisticsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StatisticsWidget(QWidget* parent = nullptr);

    void showUser(const User& user);

private slots:
    void refresh();   // opnieuw rekenen, bv. na een andere periode

private:
    QComboBox* periodCombo;
    QLabel* totalsLabel;
    QTableWidget* table;

    std::vector<Workout> workouts;   // kopie van de workouts van de gebruiker
    double bodyWeightKg = 0.0;
};
}

#endif // STATISTICSWIDGET_H
