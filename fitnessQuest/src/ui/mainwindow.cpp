// mainwindow.cpp
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "LoginWidget.h"
#include "WorkoutWidget.h"
#include "Workout.h"

#include <QDir>
#include <QLabel>
#include <QMessageBox>
#include <QStackedWidget>
#include <QStandardPaths>
#include <exception>
#include <QPushButton>
#include <QVBoxLayout>

namespace fq
{
// Vereiste 41: dynamic memory allocation (new)
// De gegenereerde UI wordt met new op de heap aangemaakt. Hij moet blijven bestaan zolang het
// venster open is, dus een lokale variabele zou te vroeg verdwijnen.
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Vereiste 47: useful usage of (modern) file-I/O
    // Bij het starten worden de opgeslagen gebruikers geladen uit users.json in de map van de app.
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    savePath = dir + "/users.json";

    // Vereiste 48: useful exception handling
    // Een kapot opslagbestand geeft een exception. We vangen hem op en tonen een melding, zodat
    // de app niet crasht maar gewoon met een lege lijst start.
    try
    {
        userManager.loadFromFile(savePath);
    }
    catch (const std::exception& error)
    {
        QMessageBox::warning(this, "Opslagbestand", error.what());
    }

    stack = new QStackedWidget(this);
    loginWidget = new LoginWidget(userManager, this);

    // Vereiste 41: dynamic memory allocation (new)
    // Het welkomstscherm bestaat uit een label en een knop. Een QStackedWidget toont maar één
    // widget per keer, dus stoppen we beide in één pagina (welcomePage) met een verticale layout.
    welcomePage = new QWidget(this);
    welcomeLabel = new QLabel(welcomePage);
    welcomeLabel->setAlignment(Qt::AlignCenter);
    logoutButton = new QPushButton("Uitloggen", welcomePage);

    workoutWidget = new WorkoutWidget(welcomePage);

    auto* welcomeLayout = new QVBoxLayout(welcomePage);
    welcomeLayout->addWidget(welcomeLabel);
    welcomeLayout->addWidget(workoutWidget);
    welcomeLayout->addWidget(logoutButton, 0, Qt::AlignHCenter);

    stack->addWidget(loginWidget);

    stack->addWidget(loginWidget);
    stack->addWidget(welcomePage);
    setCentralWidget(stack);

    // Vereiste 52: useful usage of signals/slots
    // Het hoofdvenster luistert naar UserManager en LoginWidget en past het scherm aan.
    connect(&userManager, &UserManager::userLoggedIn, this, &MainWindow::showWelcome);
    connect(&userManager, &UserManager::userLoggedOut, this, &MainWindow::showLogin);
    connect(loginWidget, &LoginWidget::accountCreated, this, &MainWindow::saveUsers);
    connect(logoutButton, &QPushButton::clicked, &userManager, &UserManager::logout);
    connect(workoutWidget, &WorkoutWidget::workoutSaved, this, &MainWindow::onWorkoutSaved);
}

// Vereiste 24: at least 2 destructors
// De destructor ruimt de UI op die in de constructor is aangemaakt.
// Vereiste 42: dynamic memory removing (delete or kill children)
// delete ui geeft het geheugen vrij dat met new is gereserveerd. Zonder deze regel lekt het geheugen.
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::showWelcome(const QString& username)
{
    welcomeLabel->setText("Welkom, " + username + "!");
    stack->setCurrentWidget(welcomePage);
}

void MainWindow::showLogin()
{
    stack->setCurrentWidget(loginWidget);
}

void MainWindow::saveUsers()
{
    if (!userManager.saveToFile(savePath))
    {
        QMessageBox::warning(this, "Opslaan", "De gebruikers konden niet worden opgeslagen.");
    }
}

// Vereiste 46: useful usage of nullptr
// getCurrentUser() geeft nullptr als niemand is ingelogd. Die controle voorkomt dat we met een
// ongeldige pointer werken.
void MainWindow::onWorkoutSaved(std::shared_ptr<Workout> workout)
{
    User* user = userManager.getCurrentUser();
    if (user == nullptr)
    {
        return;
    }

    int xp = workout->getTotalXP(user->getWeight());
    user->addWorkout(workout);
    user->addXP(xp);
    saveUsers();

    QMessageBox::information(this, "Workout opgeslagen",
                             QString("Je hebt %1 XP verdiend. Je zit nu op level %2.")
                                 .arg(xp)
                                 .arg(user->getLevel()));
}
}
