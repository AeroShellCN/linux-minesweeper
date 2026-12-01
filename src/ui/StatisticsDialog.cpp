#include "StatisticsDialog.h"

#include "Difficulty.h"
#include "Statistics.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

StatisticsDialog::StatisticsDialog(const QString &currentDifficultyId,
                                   QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("扫雷统计数据"));
    setMinimumWidth(350);

    auto *v = new QVBoxLayout(this);

    m_combo = new QComboBox;
    m_combo->addItem(tr("初级"), Difficulties::Beginner.id);
    m_combo->addItem(tr("中级"), Difficulties::Intermediate.id);
    m_combo->addItem(tr("高级"), Difficulties::Advanced.id);
    m_combo->addItem(tr("波斯尼亚"), Difficulties::Bosnia.id);
    const int idx = m_combo->findData(currentDifficultyId);
    m_combo->setCurrentIndex(qMax(0, idx));   // custom games map to Beginner
    connect(m_combo, &QComboBox::currentIndexChanged,
            this, &StatisticsDialog::refresh);
    v->addWidget(m_combo);

    auto *form = new QFormLayout;
    const char *captions[6] = {
        QT_TR_NOOP("已玩游戏:"),   QT_TR_NOOP("已胜游戏:"),
        QT_TR_NOOP("获胜率:"),     QT_TR_NOOP("最佳时间:"),
        QT_TR_NOOP("最多连胜:"),
        QT_TR_NOOP("最多连败:"),
    };
    for (int i = 0; i < 6; ++i) {
        m_values[i] = new QLabel;
        form->addRow(tr(captions[i]), m_values[i]);
    }
    v->addLayout(form);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Close);
    auto *reset = buttons->addButton(tr("重置"),
                                     QDialogButtonBox::DestructiveRole);
    connect(reset, &QPushButton::clicked, this, [this] {
        const auto answer = QMessageBox::question(
            this, tr("重置统计数据"),
            tr("您想将所有统计数据重置为零吗?"));
        if (answer == QMessageBox::Yes) {
            Stats::reset();
            refresh();
        }
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    v->addWidget(buttons);

    refresh();
}

void StatisticsDialog::refresh()
{
    const Stats::Data d = Stats::load(m_combo->currentData().toString());
    m_values[0]->setText(QString::number(d.played));
    m_values[1]->setText(QString::number(d.won));
    m_values[2]->setText(d.played > 0
                             ? QStringLiteral("%1%").arg(d.won * 100 / d.played)
                             : tr("N/A"));
    m_values[3]->setText(d.bestTime > 0
                             ? tr("%1 秒").arg(d.bestTime)
                             : tr("N/A"));
    m_values[4]->setText(QString::number(d.bestWinStreak));
    m_values[5]->setText(QString::number(d.worstLossStreak));
}
