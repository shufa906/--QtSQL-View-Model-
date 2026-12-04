#include "historywidget.h"
#include "database.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QTableView>
#include <QVBoxLayout>

HistoryWidget::HistoryWidget(QWidget *parent)
    : QWidget(parent)
{
    QPushButton *refreshButton = new QPushButton(QStringLiteral("刷新"), this);

    QHBoxLayout *toolbar = new QHBoxLayout;
    toolbar->addWidget(refreshButton);
    toolbar->addStretch();

    m_table = new QTableView(this);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet(QStringLiteral("color:#607d8b;"));

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(10, 10, 10, 8);
    root->addLayout(toolbar);
    root->addWidget(m_table, 1);
    root->addWidget(m_statusLabel);

    m_model = new QSqlQueryModel(this);
    m_table->setModel(m_model);
    m_table->horizontalHeader()->setStretchLastSection(true);

    connect(refreshButton, &QPushButton::clicked, this, &HistoryWidget::refresh);
    refresh();
}

void HistoryWidget::refresh()
{
    m_model->setQuery(QStringLiteral(
            "SELECT DATE_FORMAT(`h`.`TIMESTAMP`, '%Y-%m-%d %H:%i:%s') AS `时间`, `u`.`USERNAME` AS `账号`, "
            "`u`.`FULLNAME` AS `操作人`, `h`.`EVENT` AS `操作内容` "
            "FROM `history` `h` LEFT JOIN `user` `u` ON `h`.`USER_ID` = `u`.`ID` "
            "ORDER BY `h`.`TIMESTAMP` DESC"), Database::instance().connection());

    if (m_model->query().lastError().isValid())
        m_statusLabel->setText(QStringLiteral("加载操作记录失败：%1")
                                       .arg(m_model->query().lastError().text()));
    else
        m_statusLabel->setText(QStringLiteral("共 %1 条操作记录").arg(m_model->rowCount()));

    m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("时间"));
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("账号"));
    m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("操作人"));
    m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("操作内容"));

    if (m_model->columnCount() >= 3) {
        m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
        m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
        m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
        m_table->setColumnWidth(0, 190);
        m_table->setColumnWidth(1, 110);
        m_table->setColumnWidth(2, 130);
    }
}
