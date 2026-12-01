#include "ResultDialog.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

ResultDialog::ResultDialog(bool won, int seconds, bool record,
                           const Stats::Data *stats, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(won ? tr("游戏胜利") : tr("游戏失败"));
    setMinimumWidth(420);   // Windows 7's roomy proportions

    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(16, 14, 16, 12);
    v->setSpacing(10);

    auto *message = new QLabel(
        won ? tr("恭喜，您赢了！")
            : tr("不好意思，您输了，下次好运！"));
    message->setAlignment(Qt::AlignHCenter);
    v->addWidget(message);

    QString time = tr("时间: %1 秒").arg(seconds);
    if (won && record)
        time += QLatin1Char('\n') + tr("新纪录！");
    v->addWidget(new QLabel(time));

    if (stats) {
        v->addSpacing(8);
        auto *grid = new QGridLayout;
        grid->setHorizontalSpacing(40);
        grid->addWidget(new QLabel(tr("已玩游戏: %1").arg(stats->played)),
                        0, 0);
        grid->addWidget(new QLabel(tr("已胜游戏: %1").arg(stats->won)), 1, 0);
        const int pct = stats->played > 0 ? stats->won * 100 / stats->played : 0;
        grid->addWidget(new QLabel(tr("百分比: %1%").arg(pct)), 0, 1, 2, 1,
                        Qt::AlignVCenter);
        grid->setColumnStretch(2, 1);
        v->addLayout(grid);
    }

    auto *link = new QLabel(QStringLiteral(
        "<a href=\"https://github.com/actuallyaridan/linux-minesweeper"
        "#part-of-the-wsl-windows-alike-software-for-linux-series\">%1</a>")
        .arg(tr("联机获取更多游戏")));
    link->setOpenExternalLinks(true);
    link->setAlignment(Qt::AlignHCenter);
    v->addWidget(link);

    auto *row = new QHBoxLayout;
    row->setSpacing(8);
    auto addChoice = [this, row](const QString &text, Choice choice,
                                 bool isDefault = false) {
        auto *b = new QPushButton(text);
        b->setDefault(isDefault);
        connect(b, &QPushButton::clicked, this, [this, choice] {
            m_choice = choice;
            accept();
        });
        row->addWidget(b);
    };
    addChoice(tr("退出"), Choice::Exit);
    if (!won)
        addChoice(tr("重新开始这个游戏"), Choice::Restart);
    addChoice(tr("再玩一局"), Choice::PlayAgain, true);
    v->addSpacing(4);
    v->addLayout(row);

    // Closing the dialog any other way keeps playing, like Esc did before.
    m_choice = Choice::PlayAgain;
}
