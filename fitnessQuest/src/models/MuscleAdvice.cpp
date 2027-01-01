#include "MuscleAdvice.h"
#include "ExerciseDatabase.h"
#include "StrengthExercise.h"

#include <QUrl>
#include <algorithm>
#include <initializer_list>

namespace fq
{
std::map<Muscle, double> MuscleAdvice::weightedSets(const std::vector<Workout>& workouts)
{
    std::map<Muscle, double> sets;
    for (const Workout& workout : workouts)
    {
        for (const auto& exercise : workout.getExercises())
        {
            const auto strength = std::dynamic_pointer_cast<StrengthExercise>(exercise);
            if (strength == nullptr)
            {
                continue;   // cardio heeft geen sets
            }
            const auto& activation = exercise->getDefinition().getMuscleActivation();
            double strongest = 0.0;
            for (const auto& [muscle, share] : activation)
            {
                strongest = std::max(strongest, share);
            }
            if (strongest <= 0.0)
            {
                continue;
            }
            const double count = static_cast<double>(strength->getSets().size());
            for (const auto& [muscle, share] : activation)
            {
                sets[muscle] += count * share / strongest;
            }
        }
    }
    return sets;
}

namespace
{
double sum(const std::map<Muscle, double>& loads, std::initializer_list<Muscle> muscles)
{
    double total = 0.0;
    for (const Muscle muscle : muscles)
    {
        const auto it = loads.find(muscle);
        total += it == loads.end() ? 0.0 : it->second;
    }
    return total;
}
}

QStringList MuscleAdvice::balanceWarnings(const std::map<Muscle, double>& rawLoads)
{
    // Elk paar: twee kanten, de verhouding die nog normaal is, en wat je dan beter meer doet.
    struct Pair
    {
        QString first;
        double firstLoad;
        QString second;
        double secondLoad;
        double limit;
        QString firstTip;    // als first te veel doet
        QString secondTip;   // als second te veel doet
    };
    const Pair pairs[] = {
        {"borst", sum(rawLoads, {Muscle::UpperChest, Muscle::MiddleChest, Muscle::LowerChest}),
         "rug", sum(rawLoads, {Muscle::UpperLats, Muscle::LowerLats, Muscle::Rhomboids, Muscle::MiddleTraps, Muscle::TeresMajor}),
         1.5, "Doe meer roeien of pull-ups.", "Doe meer bankdrukken of push-ups."},
        {"voorste deltaspier", sum(rawLoads, {Muscle::FrontDeltoid}),
         "achterste deltaspier", sum(rawLoads, {Muscle::RearDeltoid}),
         2.0, "Doe face pulls of reverse flyes voor je schouders en houding.", "Doe meer drukoefeningen boven je hoofd."},
        {"quadriceps", sum(rawLoads, {Muscle::RectusFemoris, Muscle::VastusLateralis, Muscle::VastusMedialis, Muscle::VastusIntermedius}),
         "hamstrings", sum(rawLoads, {Muscle::BicepsFemoris, Muscle::Semitendinosus, Muscle::Semimembranosus}),
         2.0, "Doe Roemeense deadlifts of leg curls, dat beschermt je knieën.", "Doe meer squats of lunges."},
        {"biceps", sum(rawLoads, {Muscle::BicepsLongHead, Muscle::BicepsShortHead, Muscle::Brachialis}),
         "triceps", sum(rawLoads, {Muscle::TricepsLongHead, Muscle::TricepsLateralHead, Muscle::TricepsMedialHead}),
         1.5, "Doe meer dips of pushdowns.", "Doe meer curls of chin-ups."},
    };

    QStringList warnings;
    for (const Pair& pair : pairs)
    {
        const double high = std::max(pair.firstLoad, pair.secondLoad);
        const double low = std::min(pair.firstLoad, pair.secondLoad);
        if (high <= 0.0 || (low > 0.0 && high / low <= pair.limit))
        {
            continue;   // niet getraind, of binnen de normale verhouding
        }
        const bool firstHigh = pair.firstLoad >= pair.secondLoad;
        const QString& strong = firstHigh ? pair.first : pair.second;
        const QString& weak = firstHigh ? pair.second : pair.first;
        const QString& tip = firstHigh ? pair.firstTip : pair.secondTip;
        warnings << (low <= 0.0 ? QString("Je traint je %1 wel, maar je %2 niet. %3").arg(strong, weak, tip)
                                : QString("Je %1 doet %2 keer zoveel als je %3. %4")
                                      .arg(strong).arg(high / low, 0, 'f', 1).arg(weak, tip));
    }
    return warnings;
}

QString MuscleAdvice::html(Muscle muscle, const MuscleInfo& info, double weeks, const QDate& today)
{
    // Belasting is relatief: 1.0 is de spier die hier het meest deed.
    QString level;
    QString tip;
    if (info.load <= 0.0)
    {
        level = "niet getraind";
        tip = "Plan deze week 2 tot 3 sets met een van de oefeningen hieronder.";
    }
    else if (info.load < 0.35)
    {
        level = "weinig getraind";
        tip = "Deze spier blijft achter bij je rest. Voeg 2 tot 3 sets per week toe, of kies een oefening die hem meer gebruikt.";
    }
    else if (info.load < 0.7)
    {
        level = "gemiddeld getraind";
        tip = "Goed bezig. Wil je hem sterker maken, voeg dan 1 set toe of verhoog het gewicht een beetje.";
    }
    else
    {
        level = "veel getraind";
        tip = "Deze spier deed het meeste werk. Geef hem ongeveer 48 uur rust voor je hem weer zwaar traint.";
    }

    QString html = QString("<b>%1</b>: %2 (%3 %)<br>")
                       .arg(QString(muscleName(muscle)).toHtmlEscaped(), level)
                       .arg(static_cast<int>(info.load * 100.0 + 0.5));

    // Sets: per week als de periode minstens een week is, anders het aantal in deze workout.
    if (weeks >= 1.0)
    {
        const double perWeek = info.sets / weeks;
        html += QString("Ongeveer %1 sets per week (richtlijn voor groei: 10 tot 20).").arg(perWeek, 0, 'f', 1);
        if (info.sets > 0.0 && perWeek < 10.0)
        {
            tip += " Met minder dan 10 sets per week groeit een spier langzaam.";
        }
        html += "<br>";
    }
    else
    {
        html += QString("Ongeveer %1 sets.<br>").arg(info.sets, 0, 'f', 1);
    }

    // Herstel: hoe lang geleden je hem voor het laatst trainde
    if (info.lastTrained.isValid())
    {
        const qint64 days = info.lastTrained.daysTo(today);
        html += QString("Laatst getraind: %1.<br>")
                    .arg(days <= 0 ? QString("vandaag") : days == 1 ? QString("gisteren") : QString("%1 dagen geleden").arg(days));
    }
    html += tip.toHtmlEscaped();

    const std::vector<ExerciseDefinition> strength = ExerciseDatabase::bestFor(muscle, ExerciseType::Strength, 4);
    if (!strength.empty())
    {
        html += "<p><b>Beste oefeningen</b> (klik + om toe te voegen aan je workout):<br>";
        for (const ExerciseDefinition& exercise : strength)
        {
            const QString name = QString::fromStdString(exercise.getName());
            html += QString("<a href=\"add:%1\">+</a> <b>%2</b> (%3 % op deze spier): %4<br>")
                        .arg(QString::fromLatin1(QUrl::toPercentEncoding(name)), name.toHtmlEscaped())
                        .arg(static_cast<int>(exercise.getMuscleActivation().at(muscle) * 100.0 + 0.5))
                        .arg(QString::fromStdString(exercise.getDescription()).toHtmlEscaped());
        }
        html += "</p>";
    }
    const std::vector<ExerciseDefinition> stretch = ExerciseDatabase::bestFor(muscle, ExerciseType::Stretch, 1);
    if (!stretch.empty())
    {
        const QString name = QString::fromStdString(stretch.front().getName());
        html += QString("<p><b>Stretch na de training:</b> <a href=\"add:%1\">+</a> %2</p>")
                    .arg(QString::fromLatin1(QUrl::toPercentEncoding(name)), name.toHtmlEscaped());
    }
    return html;
}
}
