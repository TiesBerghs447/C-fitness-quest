// mainwindow.cpp
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "LoginWidget.h"
#include "WorkoutWidget.h"
#include "DashboardWidget.h"
#include "AchievementsWidget.h"
#include "HistoryWidget.h"
#include "StatisticsWidget.h"
#include "Achievements.h"
#include "Workout.h"
#include "SaveManager.h"
#include "Theme.h"
#include "BodyMapWidget.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QDir>
#include <QLabel>
#include <QMessageBox>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QTimer>
#include <exception>
#include <QPushButton>
#include <QVBoxLayout>
#include <algorithm>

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
    Theme::apply(Theme::Id::DarkBlue);   // standaardthema tot er iemand inlogt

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
        // Issue #3: eerst het beschadigde bestand veilig zetten, anders overschrijft de volgende
        // saveUsers() het en zijn alle oude accounts weg.
        const QString backup = SaveManager::backupDamagedFile(savePath);
        if (backup.isEmpty())
        {
            QMessageBox::critical(this, "Opslagbestand",
                                  QString("%1\n\nHet bestand kon niet bewaard worden en wordt overschreven "
                                          "zodra je iets opslaat. Maak eerst zelf een kopie van:\n%2")
                                      .arg(error.what(), savePath));
        }
        else
        {
            QMessageBox::warning(this, "Opslagbestand",
                                 QString("%1\n\nHet oude bestand is bewaard als:\n%2")
                                     .arg(error.what(), backup));
        }
    }

    stack = new QStackedWidget(this);
    loginWidget = new LoginWidget(userManager, this);

    // Vereiste 41: dynamic memory allocation (new)
    // Het welkomstscherm bestaat uit een label en een knop. Een QStackedWidget toont maar één
    // widget per keer, dus stoppen we beide in één pagina (welcomePage) met een verticale layout.
    // Na het inloggen: links een zijbalk met knoppen, rechts een QStackedWidget met de pagina's.
    welcomePage = new QWidget(this);
    pages = new QStackedWidget(welcomePage);

    workoutWidget = new WorkoutWidget(welcomePage);
    logoutButton = new QPushButton("Uitloggen", welcomePage);

    dashboard = new DashboardWidget(pages);

    historyPage = new HistoryWidget(pages);
    statsPage = new StatisticsWidget(pages);
    achievementsPage = new AchievementsWidget(pages);

    pages->addWidget(dashboard);
    pages->addWidget(workoutWidget);
    pages->addWidget(historyPage);
    pages->addWidget(statsPage);
    pages->addWidget(achievementsPage);

    // Zijbalk: elke knop toont een pagina. De knop van de open pagina blijft ingedrukt
    // (checkable in een exclusieve QButtonGroup), zodat je ziet waar je bent.
    auto* sidebarLayout = new QVBoxLayout;
    auto* navGroup = new QButtonGroup(this);
    auto addNav = [this, sidebarLayout, navGroup](const QString& text, QWidget* page) {
        auto* button = new QPushButton(text, welcomePage);
        button->setCheckable(true);
        navGroup->addButton(button);
        sidebarLayout->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, page] { pages->setCurrentWidget(page); });
        connect(pages, &QStackedWidget::currentChanged, button, [this, button, page] { button->setChecked(pages->currentWidget() == page); });
    };
    addNav("Dashboard", dashboard);
    addNav("Workout", workoutWidget);
    addNav("Geschiedenis", historyPage);
    addNav("Statistieken", statsPage);
    addNav("Achievements", achievementsPage);
    sidebarLayout->addStretch();
    // Thema kiezen: geldt meteen voor de hele app en wordt bij de gebruiker bewaard
    themeCombo = new QComboBox(welcomePage);
    themeCombo->addItems(Theme::names());
    sidebarLayout->addWidget(new QLabel("Thema", welcomePage));
    sidebarLayout->addWidget(themeCombo);
    sidebarLayout->addWidget(logoutButton);
    auto* deleteAccountButton = new QPushButton("Account verwijderen", welcomePage);
    sidebarLayout->addWidget(deleteAccountButton);

    auto* sidebar = new QWidget(welcomePage);
    sidebar->setObjectName("sidebar");   // voor de stylesheet (#sidebar)
    sidebar->setAttribute(Qt::WA_StyledBackground);
    sidebar->setLayout(sidebarLayout);
    sidebar->setFixedWidth(200);

    auto* shellLayout = new QHBoxLayout(welcomePage);
    shellLayout->addWidget(sidebar);
    shellLayout->addWidget(pages, 1);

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
    // Account wissen kan niet teruggedraaid worden: eerst waarschuwen, met "Nee" als standaard.
    connect(deleteAccountButton, &QPushButton::clicked, this, [this] {
        const User* user = userManager.getCurrentUser();
        if (user == nullptr)
        {
            return;
        }
        const QString question = QString("Weet je zeker dat je het account \"%1\" wilt verwijderen?\n\n"
                                         "Al je workouts, presets, level en achievements worden gewist. "
                                         "Dit kan niet ongedaan gemaakt worden.")
                                     .arg(QString::fromStdString(user->getUsername()));
        if (QMessageBox::warning(this, "Account verwijderen", question,
                                 QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        {
            return;
        }
        workoutWidget->clearWorkout();   // anders ziet de volgende gebruiker jouw blokken nog
        userManager.removeCurrentUser();
        saveUsers();
    });
    // Presets horen bij de gebruiker: opslaan of verwijderen, bewaren in users.json en de lijst
    // op het workoutscherm bijwerken.
    connect(workoutWidget, &WorkoutWidget::presetSaved, this, [this](const WorkoutPreset& preset) {
        if (User* user = userManager.getCurrentUser())
        {
            user->savePreset(preset);
            workoutWidget->setPresets(user->getPresets());
            saveUsers();
        }
    });
    connect(workoutWidget, &WorkoutWidget::presetRemoved, this, [this](const QString& name) {
        if (User* user = userManager.getCurrentUser())
        {
            user->removePreset(name.toStdString());
            workoutWidget->setPresets(user->getPresets());
            saveUsers();
        }
    });
    // De knop "Start workout" op het dashboard opent de workoutpagina (eigen signal van DashboardWidget).
    connect(themeCombo, &QComboBox::currentIndexChanged, this, [this](int index) {
        const auto id = static_cast<Theme::Id>(index);
        Theme::apply(id);
        for (BodyMapWidget* map : findChildren<BodyMapWidget*>())
        {
            const BodyMapColors colors = Theme::bodyMapColors();
            map->setBackground(colors.top, colors.bottom, colors.glow);
        }
        User* user = userManager.getCurrentUser();
        if (user != nullptr && user->getTheme() != Theme::key(id).toStdString())
        {
            user->setTheme(Theme::key(id).toStdString());
            saveUsers();
        }
    });
    connect(dashboard, &DashboardWidget::startWorkoutClicked, this, [this] { pages->setCurrentWidget(workoutWidget); });
    // + bij een oefening in de uitleg van de body map: op de geschiedenis- of statistiekenpagina
    // komt hij als blok op de workoutpagina, en die pagina gaat open.
    const auto addToWorkout = [this](const QString& name) {
        workoutWidget->addExercise(name);
        pages->setCurrentWidget(workoutWidget);
    };
    connect(historyPage, &HistoryWidget::addExerciseRequested, this, addToWorkout);
    connect(statsPage, &StatisticsWidget::addExerciseRequested, this, addToWorkout);

    // Vereiste 59: project that communicates (e.g. UART, BT) with hardware
    // De app stuurt de rusttimer naar het PSoC-bord, dat de LED laat knipperen. Is er geen bord
    // aangesloten, dan doet send() niets en werkt de app gewoon.
    serial.connectToBoard();
    connect(workoutWidget, &WorkoutWidget::restStarted, this,
            [this](int seconds) { serial.send(QString("REST %1").arg(seconds)); });
    connect(workoutWidget, &WorkoutWidget::restFinished, this, [this] { serial.send("REST_DONE"); });
    // Een aangeklikte spier verschijnt een paar seconden op het TFT-scherm.
    const auto showMuscle = [this](const QString& name, int percent, double sets) {
        serial.send(QString("MUSCLE %1 %2 %3").arg(percent).arg(qRound(sets)).arg(name));
    };
    connect(workoutWidget, &WorkoutWidget::muscleShown, this, showMuscle);
    connect(historyPage, &HistoryWidget::muscleShown, this, showMuscle);
    connect(statsPage, &StatisticsWidget::muscleShown, this, showMuscle);
    // Het TFT-scherm volgt de app: andere pagina of een gestarte workout geeft een ander scherm.
    connect(pages, &QStackedWidget::currentChanged, this, &MainWindow::updateBoardScreen);
    connect(workoutWidget, &WorkoutWidget::workoutStarted, this, &MainWindow::updateBoardScreen);
    connect(workoutWidget, &WorkoutWidget::workoutDiscarded, this, &MainWindow::updateBoardScreen);
    // Andere periode gekozen terwijl de statistieken openstaan: de radar op het bord bijwerken.
    connect(statsPage, &StatisticsWidget::radarChanged, this, [this] {
        if (pages->currentWidget() == statsPage)
        {
            updateBoardScreen();
        }
    });
    updateBoardScreen();   // bij het starten staat het inlogscherm open

    // Hartslag: elke 2 seconden "PING", zodat het bord weet dat Fitness Quest draait. Hoort het
    // bord 5 seconden niets, dan toont het "Niet gestart". Zit het bord nog niet aan de pc, dan
    // proberen we elke 2 seconden opnieuw te verbinden en sturen we meteen het juiste scherm.
    // Vereiste 41: dynamic memory allocation (new)
    // De timer wordt met new gemaakt met this als parent; Qt ruimt hem op als het venster sluit.
    auto* heartbeat = new QTimer(this);
    connect(heartbeat, &QTimer::timeout, this, [this] {
        if (serial.isConnected())
        {
            serial.send("PING");
        }
        else if (serial.connectToBoard())
        {
            updateBoardScreen();
        }
    });
    heartbeat->start(2000);
    connect(workoutWidget, &WorkoutWidget::statsChanged, this, [this](const QString& duration, double volumeKg) {
        serial.send(QString("STATS %1 %2").arg(duration).arg(volumeKg, 0, 'f', 0));
    });
}

// Vereiste 24: at least 2 destructors
// De destructor ruimt de UI op die in de constructor is aangemaakt.
// Vereiste 42: dynamic memory removing (delete or kill children)
// delete ui geeft het geheugen vrij dat met new is gereserveerd. Zonder deze regel lekt het geheugen.
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::showWelcome(const QString&)
{
    User* user = userManager.getCurrentUser();
    if (user != nullptr)
    {
        dashboard->showUser(*user);
        achievementsPage->showUser(*user);
        historyPage->showUser(*user);
        statsPage->showUser(*user);
        workoutWidget->setPresets(user->getPresets());
        workoutWidget->setBodyWeight(user->getWeight());
        themeCombo->setCurrentIndex(static_cast<int>(Theme::fromKey(QString::fromStdString(user->getTheme()))));
    }
    pages->setCurrentIndex(0);
    stack->setCurrentWidget(welcomePage);
    updateBoardScreen();
}

void MainWindow::showLogin()
{
    stack->setCurrentWidget(loginWidget);
    updateBoardScreen();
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
    // We onthouden wat de gebruiker vóór deze workout had, zodat we nieuwe achievements en
    // een level-up kunnen melden (en naar het PSoC-bord sturen).
    const std::vector<std::string> oldAchievements = Achievements::getUnlocked(*user);
    int oldLevel = user->getLevel();

    user->addWorkout(workout);
    user->addXP(xp);
    dashboard->showUser(*user);
    achievementsPage->showUser(*user);
    historyPage->showUser(*user);
    statsPage->showUser(*user);

    QString newAchievements;
    for (const std::string& name : Achievements::getUnlocked(*user))
    {
        if (std::find(oldAchievements.begin(), oldAchievements.end(), name) == oldAchievements.end())
        {
            newAchievements += "\n- " + QString::fromStdString(name);
        }
    }

    if (user->getLevel() > oldLevel)
    {
        serial.send("LEVELUP");
    }
    else if (!newAchievements.isEmpty())
    {
        serial.send("ACHIEVEMENT");
    }
    saveUsers();

    updateBoardScreen();   // workout is klaar: terug naar welkom of achievements

    QMessageBox::information(this, "Workout opgeslagen",
                             QString("Je hebt %1 XP verdiend. Je zit nu op level %2.")
                                 .arg(xp)
                                 .arg(user->getLevel())
                                 + (newAchievements.isEmpty() ? QString() : "\n\nNieuwe achievements:" + newAchievements));
}

// Vereiste 60: a nice extra that you think that should deserve grading (stuff you put time in and is not rewarded by an item above)
// De app beslist welk TFT-scherm het bord toont, passend bij de pagina die open staat (login, welkom,
// workout, achievements of statistieken met radar). Samen met PING/BYE weet het bord altijd of de app draait.
void MainWindow::updateBoardScreen()
{
    User* user = userManager.getCurrentUser();
    if (user == nullptr || stack->currentWidget() == loginWidget)
    {
        serial.send("SCREEN LOGIN");
        return;
    }

    if (pages->currentWidget() == achievementsPage)
    {
        // Eerst de lijst sturen, daarna het scherm wisselen, zodat het bord alles in één keer tekent.
        serial.send("ACHCLEAR");
        for (const AchievementStatus& status : Achievements::getAlmostDone(*user))
        {
            serial.send(QString("ACHITEM %1 %2 %3")
                            .arg(status.current)
                            .arg(status.target)
                            .arg(QString::fromStdString(status.name)));
        }
        serial.send("SCREEN ACHIEVEMENTS");
    }
    else if (pages->currentWidget() == statsPage)
    {
        // "RADAR dagen nu(6) vorige(6)", elke waarde 0 tot 100, in de volgorde van RadarAxis.
        QString radar = QString("RADAR %1").arg(statsPage->getPeriodDays());
        for (int value : statsPage->getRadarCurrent())
        {
            radar += QString(" %1").arg(value);
        }
        for (int value : statsPage->getRadarPrevious())
        {
            radar += QString(" %1").arg(value);
        }
        serial.send(radar);
        serial.send("SCREEN STATS");
    }
    else if (workoutWidget->isRunning())
    {
        serial.send("SCREEN WORKOUT");
    }
    else
    {
        serial.send(QString("WELCOME %1 %2")
                        .arg(user->getLevel())
                        .arg(QString::fromStdString(user->getUsername())));
    }
}
}
