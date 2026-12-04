#include "departmentwidget.h"
#include "database.h"
#include "historyrepository.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QTableView>
#include <QUuid>
#include <QVBoxLayout>

DepartmentWidget::DepartmentWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    setupModel();
}

void DepartmentWidget::setupUi()
{
    QPushButton *addButton = new QPushButton(QStringLiteral("添加科室"), this);
    QPushButton *deleteButton = new QPushButton(QStringLiteral("删除科室"), this);
    QPushButton *refreshButton = new QPushButton(QStringLiteral("刷新"), this);

    QHBoxLayout *toolbar = new QHBoxLayout;
    toolbar->addWidget(addButton);
    toolbar->addWidget(deleteButton);
    toolbar->addStretch();
    toolbar->addWidget(refreshButton);

    m_table = new QTableView(this);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet(QStringLiteral("color:#607d8b;"));

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(10, 10, 10, 8);
    root->addLayout(toolbar);
    root->addWidget(m_table, 1);
    root->addWidget(m_statusLabel);

    connect(addButton, &QPushButton::clicked, this, &DepartmentWidget::addDepartment);
    connect(deleteButton, &QPushButton::clicked, this, &DepartmentWidget::removeDepartment);
    connect(refreshButton, &QPushButton::clicked, this, &DepartmentWidget::refreshTable);
}

void DepartmentWidget::setupModel()
{
    m_model = new QSqlTableModel(this, Database::instance().connection());
    m_model->setTable(QStringLiteral("department"));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("科室名称"));
    if (!m_model->select())
        QMessageBox::critical(this, QStringLiteral("加载失败"), m_model->lastError().text());

    m_table->setModel(m_model);
    m_table->setColumnHidden(0, true);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setColumnWidth(1, 260);

    refreshTable();
}

void DepartmentWidget::setCurrentUser(const UserInfo &user)
{
    m_currentUser = user;
}

void DepartmentWidget::refreshTable()
{
    if (!m_model->select()) {
        QMessageBox::critical(this, QStringLiteral("刷新失败"), m_model->lastError().text());
        return;
    }
    m_statusLabel->setText(QStringLiteral("共 %1 个科室").arg(m_model->rowCount()));
}

void DepartmentWidget::addDepartment()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("添加科室"),
                                               QStringLiteral("科室名称："), QLineEdit::Normal,
                                               QString(), &ok).trimmed();
    if (!ok)
        return;
    if (name.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("科室名称不能为空。"));
        return;
    }

    QSqlQuery check(Database::instance().connection());
    check.prepare(QStringLiteral("SELECT COUNT(*) FROM `department` WHERE `NAME` = ?"));
    check.addBindValue(name);
    if (check.exec() && check.next() && check.value(0).toInt() > 0) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("科室“%1”已存在。").arg(name));
        return;
    }

    QSqlQuery insert(Database::instance().connection());
    insert.prepare(QStringLiteral("INSERT INTO `department` (`ID`, `NAME`) VALUES (?, ?)"));
    insert.addBindValue(QUuid::createUuid().toString(QUuid::WithoutBraces));
    insert.addBindValue(name);
    if (!insert.exec()) {
        QMessageBox::critical(this, QStringLiteral("添加失败"), insert.lastError().text());
        return;
    }

    refreshTable();
    HistoryRepository::logEvent(m_currentUser.id, QStringLiteral("新增科室：%1").arg(name));
}

void DepartmentWidget::removeDepartment()
{
    const QModelIndex index = m_table->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("请先选择一个科室。"));
        return;
    }

    const QSqlRecord record = m_model->record(index.row());
    const QString id = record.value(QStringLiteral("ID")).toString();
    const QString name = record.value(QStringLiteral("NAME")).toString();

    QSqlQuery count(Database::instance().connection());
    count.prepare(QStringLiteral("SELECT COUNT(*) FROM `doctor` WHERE `DEPARTMENT_ID` = ?"));
    count.addBindValue(id);
    if (count.exec() && count.next() && count.value(0).toInt() > 0) {
        QMessageBox::warning(this, QStringLiteral("无法删除"),
                             QStringLiteral("科室“%1”下还有 %2 名医生，请先调整医生所属科室。")
                                     .arg(name).arg(count.value(0).toInt()));
        return;
    }

    if (QMessageBox::question(this, QStringLiteral("确认删除"),
                              QStringLiteral("确定删除科室“%1”吗？").arg(name),
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral("DELETE FROM `department` WHERE `ID` = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"), query.lastError().text());
        return;
    }

    refreshTable();
    HistoryRepository::logEvent(m_currentUser.id, QStringLiteral("删除科室：%1").arg(name));
}
