#ifndef STATISTICSWIDGET_H
#define STATISTICSWIDGET_H

#include <QWidget>
#include <array>
#include <vector>

#include "MuscleGroup.h"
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

    // Radar voor het TFT-scherm: per as 0 tot 100, de grootste waarde van beide periodes is 100.
    using RadarValues = std::array<int, RadarAxisCount>;
    const RadarValues& getRadarCurrent() const { return radarCurrent; }
    const RadarValues& getRadarPrevious() const { return radarPrevious; }
    int getPeriodDays() const;   // 7, 30 of 0 voor "Alles"

signals:
    void radarChanged();   // nieuwe radarwaarden, bv. na een andere periode

private slots:
    void refresh();   // opnieuw rekenen, bv. na een andere periode

private:
    QComboBox* periodCombo;
    QLabel* totalsLabel;
    QTableWidget* table;
    QLabel* trendLabel;
    QTableWidget* trendTable;   // krachttrend per oefening (Eigen-regressie)

    std::vector<Workout> workouts;   // kopie van de workouts van de gebruiker
    double bodyWeightKg = 0.0;
    RadarValues radarCurrent{};
    RadarValues radarPrevious{};

    void showTrends(const User& user);
    void updateRadar(const std::vector<Workout>& current, const std::vector<Workout>& previous);
};
}

#endif // STATISTICSWIDGET_H
