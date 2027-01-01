#include "ExerciseSearchDialog.h"
#include "BodyMapWidget.h"
#include "ExerciseDatabase.h"

#include <QComboBox>
#include <algorithm>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSignalBlocker>

namespace fq
{
ExerciseSearchDialog::ExerciseSearchDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Oefening zoeken");
    resize(760, 560);

    definitions = ExerciseDatabase::getAllExercises();

    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Zoek op naam, bijvoorbeeld bench");

    // Vereiste 45: useful container class
    // De spiergroepen staan in een vector van paren (naam, categorie). We lopen er doorheen en
    // zetten ze in de keuzelijst. De categorie bewaren we als "data" bij de regel, zodat we hem
    // later weer terug kunnen vragen met currentData().
    // Soort oefening. Kracht staat standaard geselecteerd, zodat je in de sportschool meteen
    // de krachtoefeningen ziet.
    typeCombo = new QComboBox(this);
    typeCombo->addItem("Kracht", static_cast<int>(ExerciseType::Strength));
    typeCombo->addItem("Fysio", static_cast<int>(ExerciseType::Physio));
    typeCombo->addItem("Stretchen", static_cast<int>(ExerciseType::Stretch));
    typeCombo->addItem("Cardio", static_cast<int>(ExerciseType::Cardio));
    typeCombo->addItem("Alle soorten", -1);
    typeCombo->setCurrentIndex(0);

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
        {"Kuiten", ExerciseCategory::Calves},
        {"Nek", ExerciseCategory::Neck}
    };
    for (const auto& group : groups)
    {
        categoryCombo->addItem(group.first, static_cast<int>(group.second));
    }

    resultList = new QListWidget(this);

    // Uitleg van de geselecteerde oefening, zodat je ziet hoe je hem uitvoert voor je hem kiest
    descriptionLabel = new QLabel("Selecteer een oefening om de uitleg te zien.", this);
    descriptionLabel->setWordWrap(true);
    descriptionLabel->setMinimumHeight(70);

    chooseButton = new QPushButton("Kies", this);
    chooseButton->setToolTip("Vink meerdere oefeningen aan om ze in één keer toe te voegen.");

    // Naast de lijst een 3D-lichaam dat oplicht met de spieren die de oefening gebruikt.
    preview = new BodyMapWidget(this);
    preview->setToolTip("Spieren van deze oefening: rood = de belangrijkste spier");

    auto* listColumn = new QVBoxLayout;
    listColumn->addWidget(searchEdit);
    listColumn->addWidget(typeCombo);
    listColumn->addWidget(categoryCombo);
    listColumn->addWidget(resultList);
    auto* row = new QHBoxLayout;
    row->addLayout(listColumn, 3);
    row->addWidget(preview, 2);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(row, 1);
    layout->addWidget(descriptionLabel);
    layout->addWidget(chooseButton);

    // Vereiste 52: useful usage of signals/slots
    // Elke letter die je typt, en elke andere spiergroep die je kiest, ververst de lijst meteen.
    connect(searchEdit, &QLineEdit::textChanged, this, &ExerciseSearchDialog::updateList);
    connect(categoryCombo, &QComboBox::currentIndexChanged, this, &ExerciseSearchDialog::updateList);
    connect(typeCombo, &QComboBox::currentIndexChanged, this, &ExerciseSearchDialog::updateList);
    connect(chooseButton, &QPushButton::clicked, this, &ExerciseSearchDialog::onChoose);
    connect(resultList, &QListWidget::itemDoubleClicked, this, &ExerciseSearchDialog::onChoose);
    connect(resultList, &QListWidget::currentTextChanged, this, &ExerciseSearchDialog::showDescription);
    connect(resultList, &QListWidget::itemChanged, this, &ExerciseSearchDialog::onItemChanged);

    updateList();   // één keer vullen, zodat de lijst bij het openen niet leeg is
}

void ExerciseSearchDialog::updateList()
{
    // Tijdens het opnieuw vullen geen itemChanged: anders lijkt elk nieuw item een vinkje-wijziging.
    const QSignalBlocker blocker(resultList);
    resultList->clear();

    QString text = searchEdit->text().trimmed();
    const int type = typeCombo->currentData().toInt();

    // De spiergroepen horen alleen bij krachtoefeningen. Bij fysio, stretchen of cardio zetten
    // we het spiergroepfilter uit, anders zou de lijst leeg blijven.
    const bool muscleFilterUseful = type == -1 || type == static_cast<int>(ExerciseType::Strength);
    categoryCombo->setEnabled(muscleFilterUseful);
    const int category = muscleFilterUseful ? categoryCombo->currentData().toInt() : -1;

    // Vereiste 38: at least 4 useful const references for variables
    // exercise is een const referentie: geen kopie van elke oefening en de lus kan ze niet wijzigen.
    for (const ExerciseDefinition& exercise : definitions)
    {
        QString name = QString::fromStdString(exercise.getName());

        bool nameMatches = name.contains(text, Qt::CaseInsensitive);
        bool categoryMatches = category == -1 || static_cast<int>(exercise.getCategory()) == category;
        bool typeMatches = type == -1 || static_cast<int>(typeOf(exercise.getCategory())) == type;

        if (nameMatches && categoryMatches && typeMatches)
        {
            // Elke regel heeft een vinkje. Wat je eerder aanvinkte blijft aangevinkt na een nieuwe zoekterm.
            auto* item = new QListWidgetItem(name, resultList);
            item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
            item->setCheckState(chosen.contains(name) ? Qt::Checked : Qt::Unchecked);
        }
    }
}

// Vereiste 39: at least 4 useful const references for functions
// name komt binnen als const referentie: de functie leest de naam alleen en maakt geen kopie.
void ExerciseSearchDialog::showDescription(const QString& name)
{
    for (const ExerciseDefinition& exercise : definitions)
    {
        if (QString::fromStdString(exercise.getName()) == name)
        {
            descriptionLabel->setText(QString::fromStdString(exercise.getDescription()));

            // Spierverdeling van de oefening, de grootste spier wordt 1.0 (rood)
            double strongest = 0.0;
            for (const auto& [muscle, share] : exercise.getMuscleActivation())
            {
                strongest = std::max(strongest, share);
            }
            std::map<Muscle, double> loads;
            for (const auto& [muscle, share] : exercise.getMuscleActivation())
            {
                loads[muscle] = strongest > 0.0 ? share / strongest : 0.0;
            }
            preview->setMuscleLoads(loads);
            return;
        }
    }
    descriptionLabel->setText("Selecteer een oefening om de uitleg te zien.");
    preview->setMuscleLoads({});
}

QStringList ExerciseSearchDialog::selectedExercises() const
{
    return chosen;
}

void ExerciseSearchDialog::onItemChanged(QListWidgetItem* item)
{
    const QString name = item->text();
    if (item->checkState() == Qt::Checked && !chosen.contains(name))
    {
        chosen.append(name);
    }
    else if (item->checkState() == Qt::Unchecked)
    {
        chosen.removeAll(name);
    }
    chooseButton->setText(chosen.isEmpty() ? QString("Kies") : QString("Kies (%1)").arg(chosen.size()));
}

void ExerciseSearchDialog::onChoose()
{
    // Niets aangevinkt: dan telt de geselecteerde regel (zoals vroeger, ook bij dubbelklik).
    if (chosen.isEmpty())
    {
        QListWidgetItem* item = resultList->currentItem();
        if (item == nullptr)
        {
            return;   // er is niets geselecteerd, dus we doen niets
        }
        chosen.append(item->text());
    }
    accept();   // sluit het venster met het resultaat "Accepted"
}
}