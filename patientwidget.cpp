#include "patientwidget.h"
#include "patientdelegate.h"
#include "patientdialog.h"
#include "patientrepository.h"
#include "historyrepository.h"
#include "database.h"

#include <QComboBox>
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
    // 显示层做转换，编辑层仍用原始值，代理才能正确回写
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
    QPushButton *addButton = new QPushButton(QStringLiteral("添加"), this);
    QPushButton *deleteButton = new QPushButton(QStringLiteral("删除"), this);
    QPushButton *editButton = new QPushButton(QStringLiteral("修改"), this);
    QPushButton *saveButton = new QPushButton(QStringLiteral("保存表格修改"), this);

    saveButton->setToolTip(QStringLiteral("表格内直接编辑后，点此提交到数据库"));

    QHBoxLayout *toolbar = new QHBoxLayout;
    toolbar->addWidget(m_searchEdit);
    toolbar->addWidget(searchButton);
    toolbar->addWidget(resetButton);
    toolbar->addSpacing(20);
    toolbar->addWidget(addButton);
    toolbar->addWidget(editButton);
    toolbar->addWidget(deleteButton);
    toolbar->addStretch();
    toolbar->addWidget(saveButton);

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
    connect(addButton, &QPushButton::clicked, this, &PatientWidget::onAddPatient);
    connect(editButton, &QPushButton::clicked, this, &PatientWidget::onEditPatient);
    connect(deleteButton, &QPushButton::clicked, this, &PatientWidget::onDeletePatient);
    connect(saveButton, &QPushButton::clicked, this, &PatientWidget::onSubmitTableChanges);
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
    m_table->setItemDelegate(new PatientDelegate(this));
    m_table->setColumnWidth(1, 170);
    m_table->setColumnWidth(2, 90);
    m_table->setColumnWidth(4, 100);
    m_table->setColumnWidth(7, 120);
    m_table->setColumnWidth(9, 150);
    m_table->horizontalHeader()->setStretchLastSection(true);

    updateStatus(m_model->rowCount());
}

void PatientWidget::setCurrentUser(const UserInfo &user)
{
    m_currentUser = user;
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
    updateStatus(matched);

    if (matched == 0) {
        QMessageBox::information(this, QStringLiteral("查询结果"),
                                 QStringLiteral("没有找到与“%1”匹配的患者记录。").arg(keyword));
    }

    HistoryRepository::logEvent(m_currentUser.id,
                                QStringLiteral("查询患者，关键字：%1，命中 %2 条")
                                        .arg(keyword.isEmpty() ? QStringLiteral("（空，显示全部）") : keyword)
                                        .arg(matched));
}

void PatientWidget::onResetSearch()
{
    m_searchEdit->clear();
    reload(QString());
    m_searchEdit->setFocus();
}

void PatientWidget::onAddPatient()
{
    PatientDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    QVariantMap values = dialog.patientData();
    const QString idCard = values.value(QStringLiteral("ID_CARD")).toString();

    QString error;
    if (PatientRepository::idCardExists(idCard, QString(), &error)) {
        QMessageBox::warning(this, QStringLiteral("新增失败"),
                             QStringLiteral("身份证号 %1 已存在，不能重复建档。").arg(idCard));
        return;
    }
    if (!error.isEmpty()) {
        QMessageBox::critical(this, QStringLiteral("新增失败"), error);
        return;
    }

    values.insert(QStringLiteral("ID"), PatientRepository::newId());
    if (!PatientRepository::insertPatient(values, &error)) {
        QMessageBox::critical(this, QStringLiteral("新增失败"), error);
        return;
    }

    reload(m_activeFilter);
    HistoryRepository::logEvent(m_currentUser.id,
                                QStringLiteral("新增患者：%1（%2）")
                                        .arg(values.value(QStringLiteral("NAME")).toString(),
                                             idCard));
    QMessageBox::information(this, QStringLiteral("新增成功"),
                             QStringLiteral("患者 %1 已建档。").arg(values.value(QStringLiteral("NAME")).toString()));
}

void PatientWidget::onEditPatient()
{
    const int row = selectedRow();
    if (row < 0) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("请先在表格中选择一条记录。"));
        return;
    }

    const QVariantMap original = recordToMap(row);
    PatientDialog dialog(this);
    dialog.setPatient(original);
    if (dialog.exec() != QDialog::Accepted)
        return;

    QVariantMap values = dialog.patientData();
    const QString id = dialog.patientId();
    const QString idCard = values.value(QStringLiteral("ID_CARD")).toString();

    QString error;
    if (PatientRepository::idCardExists(idCard, id, &error)) {
        QMessageBox::warning(this, QStringLiteral("修改失败"),
                             QStringLiteral("身份证号 %1 已被其他患者使用。").arg(idCard));
        return;
    }
    if (!error.isEmpty()) {
        QMessageBox::critical(this, QStringLiteral("修改失败"), error);
        return;
    }

    if (!PatientRepository::updatePatient(id, values, &error)) {
        QMessageBox::critical(this, QStringLiteral("修改失败"), error);
        return;
    }

    reload(m_activeFilter);
    // 刷新后把光标定位到刚才修改的记录，避免用户找不到
    for (int r = 0; r < m_model->rowCount(); ++r) {
        if (m_model->record(r).value(QStringLiteral("ID")).toString() == id) {
            m_table->selectRow(r);
            break;
        }
    }

    HistoryRepository::logEvent(m_currentUser.id,
                                QStringLiteral("修改患者：%1（%2）")
                                        .arg(values.value(QStringLiteral("NAME")).toString(), idCard));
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
    HistoryRepository::logEvent(m_currentUser.id,
                                QStringLiteral("删除患者：%1（%2）").arg(name, idCard));
    QMessageBox::information(this, QStringLiteral("删除成功"),
                             QStringLiteral("患者 %1 的记录已删除。").arg(name));
}

void PatientWidget::onSubmitTableChanges()
{
    if (!m_model->submitAll()) {
        const QString detail = m_model->lastError().text();
        m_model->revertAll();
        QMessageBox::critical(this, QStringLiteral("保存失败"),
                              QStringLiteral("表格中的数据未能写入数据库：\n%1").arg(detail));
        return;
    }

    reload(m_activeFilter);
    HistoryRepository::logEvent(m_currentUser.id, QStringLiteral("在表格中编辑患者信息并保存"));
    QMessageBox::information(this, QStringLiteral("保存成功"), QStringLiteral("修改已提交到数据库。"));
}

