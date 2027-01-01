#include "HistoryWidget.h"
#include "User.h"
#include "Workout.h"
#include "StrengthExercise.h"
#include "CardioExercise.h"
#include "Set.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QTextBrowser>
#include <QVBoxLayout>

namespace fq
{
// Geschiedenispagina: links de lijst met workouts, rechts de details van de gekozen workout.
HistoryWidget::HistoryWidget(QWidget* parent)
    : QWidget(parent)
{
    summaryLabel = new QLabel(this);
    list = new QListWidget(this);
    details = new QTextBrowser(this);
    details->setPlaceholderText("Kies links een workout om de oefeningen en sets te zien.");

    auto* columns = new QHBoxLayout;
    columns->addWidget(list, 1);
    columns->addWidget(details, 1);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(summaryLabel);
    layout->addLayout(columns);

    // Vereiste 52: useful usage of signals/slots
    // Een andere rij kiezen toont meteen de details van die workout.
    connect(list, &QListWidget::currentRowChanged, this, &HistoryWidget::showDetails);
}

// Zet alle workouts van de gebruiker in de lijst, nieuwste bovenaan, met per workout een korte samenvatting
// (oefeningen, sets, volume en XP). De laatste workout wordt meteen geselecteerd.
void HistoryWidget::showUser(const User& user)
{
    bodyWeightKg = user.getWeight();
    workouts.assign(user.getWorkouts().rbegin(), user.getWorkouts().rend());   // nieuwste eerst

    list->clear();
    details->clear();
    for (const auto& workout : workouts)
    {
        int sets = 0;
        double volume = 0.0;
        for (const auto& exercise : workout->getExercises())
        {
            // Vereiste 27: useful proven (dynamic) polymorphism
            // Alleen krachtoefeningen hebben sets. dynamic_pointer_cast vraagt tijdens het draaien
            // of de oefening een StrengthExercise is.
            // Vereiste 46: useful usage of nullptr
            // Is het geen krachtoefening, dan is strength nullptr en tellen we hem niet mee.
            const auto strength = std::dynamic_pointer_cast<StrengthExercise>(exercise);
            if (strength != nullptr)
            {
                sets += static_cast<int>(strength->getSets().size());
                volume += strength->getTotalVolume(bodyWeightKg);
            }
        }

        list->addItem(QString("%1   %2 oefeningen, %3 sets, %4 kg, %5 XP")
                          .arg(QLocale().toString(workout->getDate(), "ddd d MMM yyyy"))
                          .arg(workout->getExerciseCount())
                          .arg(sets)
                          .arg(volume, 0, 'f', 0)
                          .arg(workout->getTotalXP(bodyWeightKg)));
    }

    summaryLabel->setText(QString("Workouts: %1").arg(static_cast<int>(workouts.size())));
    if (!workouts.empty())
    {
        list->setCurrentRow(0);   // laatste workout meteen tonen
    }
}

// Toont de gekozen workout als HTML: per krachtoefening elke set met gewicht, herhalingen en RPE, per
// cardio-oefening de duur, afstand, helling en hartslag, en onderaan het totaal aan XP en kcal.
void HistoryWidget::showDetails(int row)
{
    if (row < 0 || row >= static_cast<int>(workouts.size()))
    {
        details->clear();
        return;
    }

    const auto& workout = workouts[static_cast<std::size_t>(row)];
    QString html = QString("<h3>%1</h3>").arg(QLocale().toString(workout->getDate(), "dddd d MMMM yyyy"));
    for (const auto& exercise : workout->getExercises())
    {
        html += QString("<p><b>%1</b><br>").arg(QString::fromStdString(exercise->getName()).toHtmlEscaped());
        const auto strength = std::dynamic_pointer_cast<StrengthExercise>(exercise);
        if (strength == nullptr)
        {
            html += QString("%1 minuten").arg(exercise->getDurationMinutes());
            if (const auto cardio = std::dynamic_pointer_cast<CardioExercise>(exercise))
            {
                if (cardio->getDistanceKm() > 0.0)
                {
                    html += QString(", %1 km").arg(cardio->getDistanceKm(), 0, 'f', 2);
                }
                if (cardio->getInclinePercent() > 0.0)
                {
                    html += QString(", helling %1%").arg(cardio->getInclinePercent());
                }
                if (cardio->getAvgHeartRate() > 0)
                {
                    html += QString(", gemiddeld %1 bpm").arg(cardio->getAvgHeartRate());
                }
            }
            html += "</p>";
            continue;
        }

        int number = 1;
        for (const Set& set : strength->getSets())
        {
            html += QString("Set %1: %2 kg x %3").arg(number++).arg(set.getWeightKg()).arg(set.getReps());
            if (set.getRpe() > 0)
            {
                html += QString(" (RPE %1)").arg(set.getRpe());
            }
            html += "<br>";
        }
        html += QString("Volume: %1 kg</p>").arg(strength->getTotalVolume(bodyWeightKg), 0, 'f', 0);
    }
    html += QString("<p>Totaal: %1 XP, %2 kcal</p>")
                .arg(workout->getTotalXP(bodyWeightKg))
                .arg(workout->getTotalCalories(bodyWeightKg), 0, 'f', 0);
    details->setHtml(html);
}
}
