#ifndef DASHBOARDWIDGET_H
#define DASHBOARDWIDGET_H

#include <QWidget>

class QLabel;
class QProgressBar;
class QPushButton;
class QListWidget;

namespace fq
{
class User;

// Vereiste 51: useful Qt class (self made)
// DashboardWidget is een eigen Qt-klasse: ze erft van QWidget, gebruikt Q_OBJECT en heeft een eigen
// signal (startWorkoutClicked). Alles van de dashboardpagina (level, XP-balk, statistieken, knop en
// laatste workouts) zit hier op één plek, zodat MainWindow alleen showUser() hoeft aan te roepen.
class DashboardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DashboardWidget(QWidget *parent = nullptr);

    // Vult alle velden met de gegevens van de ingelogde gebruiker
    void showUser(const User& user);

signals:
    void startWorkoutClicked();

private:
    QLabel* welcomeLabel;
    QLabel* levelLabel;
    QProgressBar* xpBar;
    QLabel* workoutsLabel;
    QLabel* streakLabel;
    QLabel* achievementsLabel;
    QPushButton* startButton;
    QListWidget* recentList;
};
}

#endif // DASHBOARDWIDGET_H