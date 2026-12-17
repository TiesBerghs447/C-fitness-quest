#include "AchievementsWidget.h"
#include "Achievements.h"
#include "User.h"

#include <QLabel>
#include <QListWidget>
#include <QVBoxLayout>

namespace fq
{
AchievementsWidget::AchievementsWidget(QWidget *parent)
    : QWidget(parent)
{
    summaryLabel = new QLabel(this);
    list = new QListWidget(this);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(summaryLabel);
    layout->addWidget(list);
}

void AchievementsWidget::showUser(const User& user)
{
    const std::vector<AchievementStatus> all = Achievements::getAll(user);

    list->clear();
    int unlockedCount = 0;
    for (const AchievementStatus& status : all)
    {
        QString text = QString("%1  %2 - %3  (%4/%5)")
                           .arg(status.unlocked ? QString::fromUtf8("\u2714") : QString::fromUtf8("\u2716"))
                           .arg(QString::fromStdString(status.name))
                           .arg(QString::fromStdString(status.description))
                           .arg(status.current)
                           .arg(status.target);
        auto* item = new QListWidgetItem(text, list);
        if (status.unlocked)
        {
            ++unlockedCount;
        }
        else
        {
            item->setForeground(Qt::gray);   // nog niet gehaald
        }
    }

    summaryLabel->setText(QString("Achievements: %1 / %2").arg(unlockedCount).arg(static_cast<int>(all.size())));
}
}
