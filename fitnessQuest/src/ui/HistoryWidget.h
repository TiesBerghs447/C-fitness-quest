#ifndef HISTORYWIDGET_H
#define HISTORYWIDGET_H

#include <QWidget>
#include <memory>
#include <vector>

class QDateEdit;
class QLabel;
class QListWidget;
class QTextBrowser;

namespace fq
{
class User;
class Workout;
class BodyMapWidget;
class BodyMapPanel;

// Vereiste 51: useful Qt class (self made)
// Pagina Geschiedenis: bovenaan kies je zelf een periode (van/tot). Links de workouts uit die
// periode (nieuwste bovenaan), in het midden de details van de gekozen workout en rechts een
// 3D-lichaam met de spieren van de hele periode of van de gekozen workout. Erft van QWidget.
class HistoryWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HistoryWidget(QWidget* parent = nullptr);

signals:
    void addExerciseRequested(const QString& name);   // doorgegeven van de body map
    void muscleShown(const QString& name, int percent, double sets);

public:

    // Vult de lijst met de workouts van deze gebruiker
    void showUser(const User& user);

private slots:
    void showDetails(int row);
    void refresh();            // lijst en body map opnieuw vullen voor de gekozen periode
    void showWholePeriod();    // body map terug naar alle workouts van de periode

private:
    QLabel* summaryLabel;
    QListWidget* list;
    QTextBrowser* details;
    QDateEdit* fromEdit;
    QDateEdit* toEdit;
    BodyMapPanel* bodyPanel;
    BodyMapWidget* bodyMap;

    // Vereiste 45: useful container class
    // Dezelfde volgorde als de rijen in de lijst, zodat rij i hoort bij workouts[i].
    std::vector<std::shared_ptr<Workout>> workouts;      // alleen de gekozen periode
    std::vector<std::shared_ptr<Workout>> allWorkouts;   // alle workouts van de gebruiker, nieuwste eerst
    double bodyWeightKg = 0.0;
};
}

#endif // HISTORYWIDGET_H
