#ifndef HISTORYWIDGET_H
#define HISTORYWIDGET_H

#include <QWidget>
#include <memory>
#include <vector>

class QLabel;
class QListWidget;
class QTextBrowser;

namespace fq
{
class User;
class Workout;

// Vereiste 51: useful Qt class (self made)
// Pagina Geschiedenis: links alle opgeslagen workouts (nieuwste bovenaan), rechts de details van
// de geselecteerde workout met elke oefening en elke set. Erft van QWidget.
class HistoryWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HistoryWidget(QWidget* parent = nullptr);

    // Vult de lijst met de workouts van deze gebruiker
    void showUser(const User& user);

private slots:
    void showDetails(int row);

private:
    QLabel* summaryLabel;
    QListWidget* list;
    QTextBrowser* details;

    // Vereiste 45: useful container class
    // Dezelfde volgorde als de rijen in de lijst, zodat rij i hoort bij workouts[i].
    std::vector<std::shared_ptr<Workout>> workouts;
    double bodyWeightKg = 0.0;
};
}

#endif // HISTORYWIDGET_H
