#include "welcomewidget.h"

#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace {
QPushButton *createEntryButton(const QString &title, const QString &subTitle, QWidget *parent)
{
    QPushButton *button = new QPushButton(parent);
    button->setText(QStringLiteral("%1\n%2").arg(title, subTitle));
    button->setMinimumSize(190, 130);
    button->setCursor(Qt::PointingHandCursor);
    button->setStyleSheet(QStringLiteral(
            "QPushButton{background:white;border:1px solid #dfe6ee;border-radius:8px;"
            "font-size:16px;color:#24527a;padding:10px;}"
            "QPushButton:hover{border:1px solid #2c7be5;background:#f5f9ff;}"));
    return button;
}
}

WelcomeWidget::WelcomeWidget(QWidget *parent)
    : QWidget(parent)
{
    QLabel *title = new QLabel(QStringLiteral("医生工作站"), this);
    title->setStyleSheet(QStringLiteral("font-size:24px;font-weight:600;color:#1f3b57;"));

    QLabel *subTitle = new QLabel(QStringLiteral("请选择要进入的业务模块"), this);
    subTitle->setStyleSheet(QStringLiteral("color:#7f8c8d;"));

    QPushButton *patientButton = createEntryButton(QStringLiteral("患者管理"),
                                                   QStringLiteral("建档 / 查询 / 修改 / 删除"), this);
    QPushButton *doctorButton = createEntryButton(QStringLiteral("医生管理"),
                                                  QStringLiteral("医生与所属科室维护"), this);
    QPushButton *departmentButton = createEntryButton(QStringLiteral("科室管理"),
                                                      QStringLiteral("科室名称维护"), this);
    QPushButton *historyButton = createEntryButton(QStringLiteral("操作记录"),
                                                   QStringLiteral("查看登录与数据操作日志"), this);

    QGridLayout *grid = new QGridLayout;
    grid->setHorizontalSpacing(24);
    grid->setVerticalSpacing(24);
    grid->addWidget(patientButton, 0, 0);
    grid->addWidget(doctorButton, 0, 1);
    grid->addWidget(departmentButton, 0, 2);
    grid->addWidget(historyButton, 1, 0);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(50, 40, 50, 30);
    root->addWidget(title);
    root->addWidget(subTitle);
    root->addSpacing(30);
    root->addLayout(grid);
    root->addStretch();

    connect(patientButton, &QPushButton::clicked, this, &WelcomeWidget::patientClicked);
    connect(doctorButton, &QPushButton::clicked, this, &WelcomeWidget::doctorClicked);
    connect(departmentButton, &QPushButton::clicked, this, &WelcomeWidget::departmentClicked);
    connect(historyButton, &QPushButton::clicked, this, &WelcomeWidget::historyClicked);
}
