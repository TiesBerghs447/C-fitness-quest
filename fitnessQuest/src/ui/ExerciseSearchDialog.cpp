#include "ExerciseSearchDialog.h"
#include "ExerciseDatabase.h"

#include <QComboBox>
#include <QLineEdit>
#include <QListWidget>
#include <QVBoxLayout>
#include <QPushButton>

namespace fq
{
ExerciseSearchDialog::ExerciseSearchDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Oefening zoeken");
    resize(400, 500);

    definitions = ExerciseDatabase::getAllExercises();

    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Zoek op naam, bijvoorbeeld bench");

    // Vereiste 45: useful container class
    // De spiergroepen staan in een vector van paren (naam, categorie). We lopen er doorheen en
    // zetten ze in de keuzelijst. De categorie bewaren we als "data" bij de regel, zodat we hem
    // later weer terug kunnen vragen met currentData().
    categoryCombo = new QComboBox(this);
    categoryCombo->addItem("Alle spiergroepen", -1);
    const std::vector<std::pair<QString, ExerciseCategory>> groups = {
        {"Borst", ExerciseCategory::Chest},
        {"Schouders", ExerciseCategory::Shoulders},
        {"Rug", ExerciseCategory::Back},
        {"Biceps", ExerciseCategory::Biceps},
        {"Triceps", ExerciseCategory::Triceps},
        {"Onderarmen", ExerciseCategory::Forearms},
        {"Buik", ExerciseCategory::Abs},
        {"Quadriceps", ExerciseCategory::Quadriceps},
        {"Hamstrings", ExerciseCategory::Hamstrings},
        {"Billen", ExerciseCategory::Glutes},
        {"Kuiten", ExerciseCategory::Calves}
    };
    for (const auto& group : groups)
    {
        categoryCombo->addItem(group.first, static_cast<int>(group.second));
    }

    resultList = new QListWidget(this);

    chooseButton = new QPushButton("Kies", this);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(searchEdit);
    layout->addWidget(categoryCombo);
    layout->addWidget(resultList);
    layout->addWidget(chooseButton);

    // Vereiste 52: useful usage of signals/slots
    // Elke letter die je typt, en elke andere spiergroep die je kiest, ververst de lijst meteen.
    connect(searchEdit, &QLineEdit::textChanged, this, &ExerciseSearchDialog::updateList);
    connect(categoryCombo, &QComboBox::currentIndexChanged, this, &ExerciseSearchDialog::updateList);
    connect(chooseButton, &QPushButton::clicked, this, &ExerciseSearchDialog::onChoose);
    connect(resultList, &QListWidget::itemDoubleClicked, this, &ExerciseSearchDialog::onChoose);

    updateList();   // één keer vullen, zodat de lijst bij het openen niet leeg is
}

void ExerciseSearchDialog::updateList()
{
    resultList->clear();

    QString text = searchEdit->text().trimmed();
    int category = categoryCombo->currentData().toInt();

    // Vereiste 38: at least 4 useful const references for variables
    // exercise is een const referentie: geen kopie van elke oefening en de lus kan ze niet wijzigen.
    for (const ExerciseDefinition& exercise : definitions)
    {
        QString name = QString::fromStdString(exercise.getName());

        bool nameMatches = name.contains(text, Qt::CaseInsensitive);
        bool categoryMatches = category == -1 || static_cast<int>(exercise.getCategory()) == category;

        if (nameMatches && categoryMatches)
        {
            resultList->addItem(name);
        }
    }
}

QString ExerciseSearchDialog::selectedExercise() const
{
    return chosen;
}

void ExerciseSearchDialog::onChoose()
{
    QListWidgetItem* item = resultList->currentItem();
    if (item == nullptr)
    {
        return;   // er is niets geselecteerd, dus we doen niets
    }

    chosen = item->text();
    accept();   // sluit het venster met het resultaat "Accepted"
}
}