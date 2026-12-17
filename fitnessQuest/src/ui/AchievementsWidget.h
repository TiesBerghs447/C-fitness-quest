#ifndef ACHIEVEMENTSWIDGET_H
#define ACHIEVEMENTSWIDGET_H

#include <QWidget>

class QLabel;
class QListWidget;

namespace fq
{
class User;

// Vereiste 51: useful Qt class (self made)
// Pagina met alle achievements: gehaalde staan wit met een vinkje, nog niet gehaalde grijs.
// De klasse erft van QWidget en vraagt de lijst op bij Achievements, zodat de regels op één plek blijven.
class AchievementsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AchievementsWidget(QWidget *parent = nullptr);

    // Vult de lijst met de achievements van deze gebruiker
    void showUser(const User& user);

private:
    QLabel* summaryLabel;
    QListWidget* list;
};
}

#endif // ACHIEVEMENTSWIDGET_H
