#include "BodyMapPanel.h"
#include "BodyMapWidget.h"
#include "MuscleAdvice.h"

#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStandardPaths>
#include <QTextBrowser>
#include <QUrl>
#include <QVBoxLayout>

namespace fq
{
BodyMapPanel::BodyMapPanel(QWidget* parent)
    : QWidget(parent)
{
    titleLabel = new QLabel(this);
    bodyMap = new BodyMapWidget(this);
    balanceLabel = new QLabel(this);
    balanceLabel->setWordWrap(true);
    balanceLabel->setStyleSheet("color: #c77800;");
    balanceLabel->hide();
    advice = new QTextBrowser(this);
    advice->setMaximumHeight(200);
    advice->setOpenLinks(false);   // links "add:<naam>" zelf afhandelen in plaats van openen
    clearAdvice();

    auto* frontButton = new QPushButton("Voor", this);
    auto* backButton = new QPushButton("Achter", this);
    auto* wholeButton = new QPushButton("Heel lichaam", this);
    recoveryButton = new QPushButton("Herstel", this);
    recoveryButton->setCheckable(true);
    recoveryButton->setToolTip("Rood = net getraind, groen = hersteld (na ongeveer 3 dagen)");
    auto* saveButton = new QPushButton("Opslaan als PNG", this);
    auto* viewButtons = new QHBoxLayout;
    viewButtons->addWidget(frontButton);
    viewButtons->addWidget(backButton);
    viewButtons->addWidget(wholeButton);
    auto* extraButtons = new QHBoxLayout;
    extraButtons->addWidget(recoveryButton);
    extraButtons->addWidget(saveButton);
    buttons = new QVBoxLayout;
    buttons->addLayout(viewButtons);
    buttons->addLayout(extraButtons);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(titleLabel);
    layout->addWidget(bodyMap, 1);
    layout->addLayout(buttons);
    layout->addWidget(balanceLabel);
    layout->addWidget(advice);

    // Vereiste 52: useful usage of signals/slots
    // Klikt de gebruiker een spier aan, dan zoomt het lichaam in en verschijnt hier de uitleg.
    connect(frontButton, &QPushButton::clicked, bodyMap, &BodyMapWidget::showFront);
    connect(backButton, &QPushButton::clicked, bodyMap, &BodyMapWidget::showBack);
    connect(wholeButton, &QPushButton::clicked, bodyMap, &BodyMapWidget::clearFocus);
    connect(recoveryButton, &QPushButton::toggled, this, [this](bool on) {
        bodyMap->setColorMode(on ? BodyMapWidget::ColorMode::Recovery : BodyMapWidget::ColorMode::Load);
    });
    connect(saveButton, &QPushButton::clicked, this, &BodyMapPanel::saveImage);
    connect(bodyMap, &BodyMapWidget::muscleClicked, this, &BodyMapPanel::showAdvice);
    connect(bodyMap, &BodyMapWidget::focusCleared, this, &BodyMapPanel::clearAdvice);
    connect(bodyMap, &BodyMapWidget::loadsChanged, this, &BodyMapPanel::updateBalance);
    connect(advice, &QTextBrowser::anchorClicked, this, &BodyMapPanel::onLinkClicked);
}

void BodyMapPanel::setTitle(const QString& title)
{
    titleLabel->setText(title);
}

void BodyMapPanel::setShowBalance(bool show)
{
    showBalance = show;
    updateBalance();
}

void BodyMapPanel::showAdvice(Muscle muscle, double load)
{
    const MuscleInfo info = bodyMap->infoOf(muscle);
    advice->setHtml(MuscleAdvice::html(muscle, info, bodyMap->getWeeks(), QDate::currentDate()));
    emit muscleShown(muscleName(muscle), static_cast<int>(load * 100.0 + 0.5), info.sets);
}

void BodyMapPanel::clearAdvice()
{
    advice->setHtml("<i>Klik op een spier om in te zoomen en te zien hoe je hem beter traint.</i>");
}

void BodyMapPanel::updateBalance()
{
    const QStringList warnings = showBalance ? MuscleAdvice::balanceWarnings(bodyMap->getRawLoads()) : QStringList();
    balanceLabel->setText(warnings.join("\n"));
    balanceLabel->setVisible(!warnings.isEmpty());
}

void BodyMapPanel::onLinkClicked(const QUrl& url)
{
    if (url.scheme() == "add")
    {
        emit addExerciseRequested(url.path());
    }
}

// Vereiste 47: useful usage of (modern) file-I/O
// Het lichaam zoals je het nu ziet als afbeelding bewaren, bv. voor een verslag of om te delen.
void BodyMapPanel::saveImage()
{
    const QString start = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/body-map.png";
    const QString path = QFileDialog::getSaveFileName(this, "Body map opslaan", start, "PNG-afbeelding (*.png)");
    if (path.isEmpty())
    {
        return;   // geannuleerd
    }
    if (!bodyMap->grabFramebuffer().save(path, "PNG"))
    {
        QMessageBox::warning(this, "Opslaan mislukt", "De afbeelding kon niet worden opgeslagen in\n" + path);
    }
}
}
