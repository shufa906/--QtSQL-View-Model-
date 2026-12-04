#include "patientwidget.h"
#include "patientrepository.h"
#include "database.h"

#include <QDate>
#include <QDateTime>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QTableView>
#include <QVBoxLayout>

PatientWidget::PatientWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    setupModel();
}

PatientTableModel::PatientTableModel(QObject *parent, QSqlDatabase db)
    : QSqlTableModel(parent, db)
{
}

QVariant PatientTableModel::data(const QModelIndex &index, int role) const
{
    // 显示层做转换，编辑层仍用原始值
    if (role == Qt::DisplayRole) {
        if (index.column() == 3) {
            return QSqlTableModel::data(index, Qt::EditRole).toInt() == 1
                    ? QStringLiteral("男") : QStringLiteral("女");
        }
        if (index.column() == 4) {
            const QDate date = QSqlTableModel::data(index, Qt::EditRole).toDate();
            if (date.isValid())
                return date.toString(QStringLiteral("yyyy-MM-dd"));
        }
        if (index.column() == 5 || index.column() == 6) {
            const QVariant value = QSqlTableModel::data(index, Qt::EditRole);
            if (value.isValid())
                return QString::number(value.toDouble(), 'f', 1);
        }
    }
    return QSqlTableModel::data(index, role);
}

void PatientWidget::setupUi()
{
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("输入姓名 / 身份证号 / 手机号"));
    m_searchEdit->setMinimumWidth(240);
    m_searchEdit->setClearButtonEnabled(true);

    QPushButton *searchButton = new QPushButton(QStringLiteral("查找"), this);
    QPushButton *resetButton = new QPushButton(QStringLiteral("重置"), this);
    QPushButton *deleteButton = new QPushButton(QStringLiteral("删除"), this);

    QHBoxLayout *toolbar = new QHBoxLayout;
    toolbar->addWidget(m_searchEdit);
    toolbar->addWidget(searchButton);
    toolbar->addWidget(resetButton);
    toolbar->addSpacing(20);
    toolbar->addWidget(deleteButton);
    toolbar->addStretch();

    m_table = new QTableView(this);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setAlternatingRowColors(true);
    m_table->setSortingEnabled(false);
    m_table->verticalHeader()->setVisible(false);
    m_table->setMinimumHeight(380);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet(QStringLiteral("color:#607d8b;"));

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(10, 10, 10, 8);
    root->addLayout(toolbar);
    root->addWidget(m_table, 1);
    root->addWidget(m_statusLabel);

    connect(searchButton, &QPushButton::clicked, this, &PatientWidget::onSearch);
    connect(resetButton, &QPushButton::clicked, this, &PatientWidget::onResetSearch);
    connect(deleteButton, &QPushButton::clicked, this, &PatientWidget::onDeletePatient);
}

void PatientWidget::setupModel()
{
    m_model = new PatientTableModel(this, Database::instance().connection());
    m_model->setTable(QStringLiteral("patient"));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("身份证号"));
    m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("姓名"));
    m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("性别"));
    m_model->setHeaderData(4, Qt::Horizontal, QStringLiteral("出生日期"));
    m_model->setHeaderData(5, Qt::Horizontal, QStringLiteral("身高"));
    m_model->setHeaderData(6, Qt::Horizontal, QStringLiteral("体重"));
    m_model->setHeaderData(7, Qt::Horizontal, QStringLiteral("手机号"));
    m_model->setHeaderData(8, Qt::Horizontal, QStringLiteral("年龄"));
    m_model->setHeaderData(9, Qt::Horizontal, QStringLiteral("建档时间"));

    m_model->select();

    m_table->setModel(m_model);
    m_table->setColumnHidden(0, true);
    m_table->setColumnWidth(1, 170);
    m_table->setColumnWidth(2, 90);
    m_table->setColumnWidth(4, 100);
    m_table->setColumnWidth(7, 120);
    m_table->setColumnWidth(9, 150);
    m_table->horizontalHeader()->setStretchLastSection(true);

    updateStatus(m_model->rowCount());
}

void PatientWidget::refresh()
{
    reload(m_activeFilter);
}

void PatientWidget::reload(const QString &filter)
{
    m_activeFilter = filter;
    m_model->setFilter(filter);
    if (!m_model->select()) {
        QMessageBox::critical(this, QStringLiteral("刷新失败"), m_model->lastError().text());
        return;
    }
    updateStatus(m_model->rowCount());
}

void PatientWidget::updateStatus(int matchedRows)
{
    QString text = QStringLiteral("当前显示 %1 条记录　|　数据库时间 %2")
                           .arg(matchedRows)
                           .arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")));
    if (matchedRows == 0)
        text = QStringLiteral("未找到匹配的记录，可清空关键字后重新查询。");
    m_statusLabel->setText(text);
}

int PatientWidget::selectedRow() const
{
    const QModelIndex index = m_table->currentIndex();
    if (!index.isValid())
        return -1;
    return index.row();
}

QVariantMap PatientWidget::recordToMap(int row) const
{
    QVariantMap map;
    const QSqlRecord record = m_model->record(row);
    for (int i = 0; i < record.count(); ++i)
        map.insert(record.fieldName(i), record.value(i));
    return map;
}

void PatientWidget::onSearch()
{
    const QString keyword = m_searchEdit->text().trimmed();

    QString error;
    const int matched = PatientRepository::countByKeyword(keyword, &error);
    if (matched < 0) {
        QMessageBox::critical(this, QStringLiteral("查询失败"), error);
        return;
    }

    reload(PatientRepository::buildFilter(keyword));

    if (matched == 0) {
        QMessageBox::information(this, QStringLiteral("查询结果"),
                                 QStringLiteral("没有找到与“%1”匹配的患者记录。").arg(keyword));
    }
}

void PatientWidget::onResetSearch()
{
    m_searchEdit->clear();
    reload(QString());
    m_searchEdit->setFocus();
}

void PatientWidget::onDeletePatient()
{
    const int row = selectedRow();
    if (row < 0) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("请先在表格中选择一条记录。"));
        return;
    }

    const QVariantMap record = recordToMap(row);
    const QString id = record.value(QStringLiteral("ID")).toString();
    const QString name = record.value(QStringLiteral("NAME")).toString();
    const QString idCard = record.value(QStringLiteral("ID_CARD")).toString();

    const QMessageBox::StandardButton answer = QMessageBox::question(
            this, QStringLiteral("确认删除"),
            QStringLiteral("确定要删除患者“%1”（身份证号 %2）吗？\n删除后不可恢复。").arg(name, idCard),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    QString error;
    if (!PatientRepository::deletePatient(id, &error)) {
        QMessageBox::critical(this, QStringLiteral("删除失败"), error);
        return;
    }

    reload(m_activeFilter);
    QMessageBox::information(this, QStringLiteral("删除成功"),
                             QStringLiteral("患者 %1 的记录已删除。").arg(name));
}
