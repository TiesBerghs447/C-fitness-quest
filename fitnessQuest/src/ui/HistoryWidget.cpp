#include "HistoryWidget.h"
#include "User.h"
#include "Workout.h"
#include "StrengthExercise.h"
#include "CardioExercise.h"
#include "Set.h"
#include "BodyMapPanel.h"
#include "BodyMapWidget.h"

#include <QDateEdit>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>
#include <QTextBrowser>
#include <QVBoxLayout>

namespace fq
{
// Geschiedenispagina: bovenaan de periode, daaronder lijst, details en body map naast elkaar.
HistoryWidget::HistoryWidget(QWidget* parent)
    : QWidget(parent)
{
    summaryLabel = new QLabel(this);
    list = new QListWidget(this);
    details = new QTextBrowser(this);
    details->setPlaceholderText("Kies links een workout om de oefeningen en sets te zien.");

    // Zelf een periode kiezen, met een kalender om op te klikken
    fromEdit = new QDateEdit(QDate::currentDate().addDays(-29), this);
    toEdit = new QDateEdit(QDate::currentDate(), this);
    for (QDateEdit* edit : {fromEdit, toEdit})
    {
        edit->setCalendarPopup(true);
        edit->setDisplayFormat("d MMM yyyy");
    }
    auto* periodBar = new QHBoxLayout;
    periodBar->addWidget(new QLabel("Van", this));
    periodBar->addWidget(fromEdit);
    periodBar->addWidget(new QLabel("tot en met", this));
    periodBar->addWidget(toEdit);
    periodBar->addStretch();
    periodBar->addWidget(summaryLabel);

    bodyPanel = new BodyMapPanel(this);
    bodyMap = bodyPanel->map();
    auto* periodButton = new QPushButton("Hele periode op het lichaam", this);
    bodyPanel->buttonArea()->addWidget(periodButton);

    auto* columns = new QHBoxLayout;
    columns->addWidget(list, 1);
    columns->addWidget(details, 1);
    columns->addWidget(bodyPanel, 1);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(periodBar);
    layout->addLayout(columns);

    // Vereiste 52: useful usage of signals/slots
    // Een andere rij kiezen toont meteen de details van die workout, een andere datum een andere periode.
    connect(list, &QListWidget::currentRowChanged, this, &HistoryWidget::showDetails);
    connect(fromEdit, &QDateEdit::dateChanged, this, &HistoryWidget::refresh);
    connect(toEdit, &QDateEdit::dateChanged, this, &HistoryWidget::refresh);
    connect(periodButton, &QPushButton::clicked, this, &HistoryWidget::showWholePeriod);
    connect(bodyPanel, &BodyMapPanel::addExerciseRequested, this, &HistoryWidget::addExerciseRequested);
    connect(bodyPanel, &BodyMapPanel::muscleShown, this, &HistoryWidget::muscleShown);
}

// Bewaart alle workouts van de gebruiker, nieuwste eerst, en toont de gekozen periode.
void HistoryWidget::showUser(const User& user)
{
    bodyWeightKg = user.getWeight();
    allWorkouts.assign(user.getWorkouts().rbegin(), user.getWorkouts().rend());
    refresh();
}

// Zet de workouts uit de periode in de lijst, met per workout een korte samenvatting
// (oefeningen, sets, volume en XP). De body map toont de hele periode.
void HistoryWidget::refresh()
{
    const QDate from = fromEdit->date();
    const QDate to = toEdit->date();
    workouts.clear();
    for (const auto& workout : allWorkouts)
    {
        if (workout->getDate() >= from && workout->getDate() <= to)
        {
            workouts.push_back(workout);
        }
    }

    list->blockSignals(true);   // anders toont elke nieuwe rij even zijn eigen workout op de body map
    list->clear();
    list->blockSignals(false);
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

    summaryLabel->setText(QString("Workouts in deze periode: %1").arg(static_cast<int>(workouts.size())));
    showWholePeriod();
}

// Body map met alle spieren uit de gekozen periode, rood = het meest getraind.
void HistoryWidget::showWholePeriod()
{
    std::vector<Workout> copies;
    for (const auto& workout : workouts)
    {
        copies.push_back(*workout);
    }
    bodyMap->showWorkouts(copies, bodyWeightKg, static_cast<int>(fromEdit->date().daysTo(toEdit->date())) + 1);
    bodyPanel->setTitle(QString("Getraind van %1 tot en met %2:")
                          .arg(QLocale().toString(fromEdit->date(), "d MMM"))
                          .arg(QLocale().toString(toEdit->date(), "d MMM yyyy")));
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
    bodyMap->showWorkouts({*workout}, bodyWeightKg);
    bodyPanel->setTitle(QString("Getraind op %1:").arg(QLocale().toString(workout->getDate(), "d MMM yyyy")));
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
