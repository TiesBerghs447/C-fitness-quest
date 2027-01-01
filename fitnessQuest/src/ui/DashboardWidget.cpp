#include "DashboardWidget.h"
#include "Achievements.h"
#include "User.h"
#include "Workout.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QVBoxLayout>

namespace fq
{
// Startpagina na het inloggen: welkom, level met XP-balk, workouts, streak, achievements,
// de knop "Start workout" en de laatste drie workouts.
DashboardWidget::DashboardWidget(QWidget *parent)
    : QWidget(parent)
{
    welcomeLabel = new QLabel(this);
    levelLabel = new QLabel(this);
    xpBar = new QProgressBar(this);
    workoutsLabel = new QLabel(this);
    streakLabel = new QLabel(this);
    achievementsLabel = new QLabel(this);
    startButton = new QPushButton("Start workout", this);
    recentList = new QListWidget(this);

    auto* statsRow = new QHBoxLayout;
    statsRow->addWidget(workoutsLabel);
    statsRow->addWidget(streakLabel);
    statsRow->addWidget(achievementsLabel);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(welcomeLabel);
    layout->addWidget(levelLabel);
    layout->addWidget(xpBar);
    layout->addLayout(statsRow);
    layout->addWidget(startButton);
    layout->addWidget(new QLabel("Laatste workouts", this));
    layout->addWidget(recentList);

    // Vereiste 52: useful usage of signals/slots
    // Een signal kan direct op een ander signal worden aangesloten: de klik op de knop wordt doorgegeven
    // als startWorkoutClicked, zodat MainWindow alleen naar dit ene signal hoeft te luisteren.
    connect(startButton, &QPushButton::clicked, this, &DashboardWidget::startWorkoutClicked);
}

// Vult alle labels met de gegevens van de ingelogde gebruiker. Wordt opnieuw aangeroepen na elke
// opgeslagen workout, zodat level, streak en achievements meteen kloppen.
void DashboardWidget::showUser(const User& user)
{
    welcomeLabel->setText("Welkom, " + QString::fromStdString(user.getUsername()) + "!");
    levelLabel->setText(QString("Level %1").arg(user.getLevel()));

    // Voor het volgende level heb je level * 100 XP nodig (zie User::addXP)
    xpBar->setMaximum(user.getLevel() * 100);
    xpBar->setValue(user.getXP());
    xpBar->setFormat("%v / %m XP");

    workoutsLabel->setText(QString("Workouts: %1").arg(user.getWorkoutCount()));
    streakLabel->setText(QString(user.getStreak() == 1 ? "Streak: %1 week" : "Streak: %1 weken").arg(user.getStreak()));

    const size_t unlocked = Achievements::getUnlocked(user).size();
    const size_t total = Achievements::getAll(user).size();
    achievementsLabel->setText(QString("Achievements: %1 / %2")
                                   .arg(static_cast<int>(unlocked))
                                   .arg(static_cast<int>(total)));

    // De workouts staan van oud naar nieuw, dus we lopen achteruit voor de laatste drie.
    recentList->clear();
    const auto& workouts = user.getWorkouts();
    int shown = 0;
    for (auto it = workouts.rbegin(); it != workouts.rend() && shown < 3; ++it, ++shown)
    {
        recentList->addItem(QString("%1 - %2 oefeningen")
                                .arg((*it)->getDate().toString("dd-MM-yyyy"))
                                .arg((*it)->getExerciseCount()));
    }
}
}