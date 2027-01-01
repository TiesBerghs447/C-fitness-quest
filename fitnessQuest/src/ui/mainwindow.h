// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QString>

#include "SerialConnection.h"
#include "UserManager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QLabel;
class QStackedWidget;
class QComboBox;
class QPushButton;

// Vereiste 36: everything in one or more self-made useful namespace(s)
// Ook de UI zit in namespace fq, zodat de naam MainWindow nooit botst met andere code.
namespace fq
{
class LoginWidget;
class Workout;
class WorkoutWidget;
class DashboardWidget;
class AchievementsWidget;
class HistoryWidget;
class StatisticsWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void showWelcome(const QString& username);
    void showLogin();
    void saveUsers();
    void onWorkoutSaved(std::shared_ptr<Workout> workout);

private:
    // Vertelt het PSoC-bord welk scherm het moet tonen (inloggen, welkom, workout of achievements)
    void updateBoardScreen();

    Ui::MainWindow *ui;
    UserManager userManager;   // gewoon lid (geen parent), dus geen dubbele delete
    SerialConnection serial;   // verbinding met het PSoC-bord
    QString savePath;
    QStackedWidget* stack;
    QStackedWidget* pages;
    LoginWidget* loginWidget;
    DashboardWidget* dashboard;
    AchievementsWidget* achievementsPage;
    HistoryWidget* historyPage;
    StatisticsWidget* statsPage;
    QWidget* welcomePage;
    QPushButton* logoutButton;
    QComboBox* themeCombo;   // thema van de app, per gebruiker bewaard
    WorkoutWidget* workoutWidget;
};
}
#endif // MAINWINDOW_H
