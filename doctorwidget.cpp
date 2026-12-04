#include "doctorwidget.h"
#include "database.h"
#include "historyrepository.h"

#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlRelationalDelegate>
#include <QSqlRelationalTableModel>
#include <QTableView>
#include <QUuid>
#include <QVBoxLayout>

namespace {

class DoctorDialog : public QDialog
{
public:
    explicit DoctorDialog(QWidget *parent = nullptr) : QDialog(parent)
    {
        setWindowTitle(QStringLiteral("新增医生"));
        setModal(true);
        resize(340, 200);

        m_noEdit = new QLineEdit(this);
        m_nameEdit = new QLineEdit(this);
        m_deptCombo = new QComboBox(this);

        QSqlQuery query(Database::instance().connection());
        query.exec(QStringLiteral("SELECT `ID`, `NAME` FROM `department` ORDER BY `NAME`"));
        while (query.next())
            m_deptCombo->addItem(query.value(1).toString(), query.value(0).toString());

        QFormLayout *form = new QFormLayout;
        form->addRow(QStringLiteral("工号："), m_noEdit);
        form->addRow(QStringLiteral("姓名："), m_nameEdit);
        form->addRow(QStringLiteral("科室："), m_deptCombo);

        QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("保存"));
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));

        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->addLayout(form);
        layout->addWidget(buttons);

        connect(buttons, &QDialogButtonBox::accepted, this, &DoctorDialog::validateAndAccept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    }

    QString employeeNo() const { return m_noEdit->text().trimmed(); }
    QString doctorName() const { return m_nameEdit->text().trimmed(); }
    QString departmentId() const { return m_deptCombo->currentData().toString(); }

private:
    void validateAndAccept()
    {
        if (employeeNo().isEmpty() || doctorName().isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("工号和姓名不能为空。"));
            return;
        }
        if (!QRegularExpression(QStringLiteral("^[A-Za-z0-9]{3,20}$")).match(employeeNo()).hasMatch()) {
            QMessageBox::warning(this, QStringLiteral("提示"),
                                 QStringLiteral("工号只能是 3~20 位字母或数字。"));
            return;
        }
        accept();
    }

    QLineEdit *m_noEdit;
    QLineEdit *m_nameEdit;
    QComboBox *m_deptCombo;
};

}

DoctorWidget::DoctorWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    setupModel();
}

void DoctorWidget::setupUi()
{
    QPushButton *addButton = new QPushButton(QStringLiteral("添加医生"), this);
    QPushButton *deleteButton = new QPushButton(QStringLiteral("删除医生"), this);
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

    connect(addButton, &QPushButton::clicked, this, &DoctorWidget::addDoctor);
    connect(deleteButton, &QPushButton::clicked, this, &DoctorWidget::removeDoctor);
    connect(refreshButton, &QPushButton::clicked, this, &DoctorWidget::refreshTable);
}

void DoctorWidget::setupModel()
{
    m_model = new QSqlRelationalTableModel(this, Database::instance().connection());
    m_model->setTable(QStringLiteral("doctor"));
    m_model->setRelation(3, QSqlRelation(QStringLiteral("department"), QStringLiteral("ID"),
                                         QStringLiteral("NAME")));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("工号"));
    m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("姓名"));
    m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("所属科室"));

    if (!m_model->select())
        QMessageBox::critical(this, QStringLiteral("加载失败"), m_model->lastError().text());

    m_table->setModel(m_model);
    m_table->setItemDelegate(new QSqlRelationalDelegate(m_table));
    m_table->setColumnHidden(0, true);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setColumnWidth(1, 140);
    m_table->setColumnWidth(2, 140);

    refreshTable();
}

void DoctorWidget::setCurrentUser(const UserInfo &user)
{
    m_currentUser = user;
}

void DoctorWidget::refreshTable()
{
    if (!m_model->select()) {
        QMessageBox::critical(this, QStringLiteral("刷新失败"), m_model->lastError().text());
        return;
    }
    m_statusLabel->setText(QStringLiteral("当前科室与医生共 %1 条记录").arg(m_model->rowCount()));
}

void DoctorWidget::addDoctor()
{
    DoctorDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    if (dialog.departmentId().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("提示"),
                             QStringLiteral("请先在“科室管理”中添加科室。"));
        return;
    }

    QSqlQuery check(Database::instance().connection());
    check.prepare(QStringLiteral("SELECT COUNT(*) FROM `doctor` WHERE `EMPLOYEE_NO` = ?"));
    check.addBindValue(dialog.employeeNo());
    if (check.exec() && check.next() && check.value(0).toInt() > 0) {
        QMessageBox::warning(this, QStringLiteral("添加失败"),
                             QStringLiteral("工号 %1 已存在。").arg(dialog.employeeNo()));
        return;
    }

    QSqlQuery insert(Database::instance().connection());
    insert.prepare(QStringLiteral(
            "INSERT INTO `doctor` (`ID`, `EMPLOYEE_NO`, `NAME`, `DEPARTMENT_ID`) VALUES (?, ?, ?, ?)"));
    insert.addBindValue(QUuid::createUuid().toString(QUuid::WithoutBraces));
    insert.addBindValue(dialog.employeeNo());
    insert.addBindValue(dialog.doctorName());
    insert.addBindValue(dialog.departmentId());

    if (!insert.exec()) {
        QMessageBox::critical(this, QStringLiteral("添加失败"), insert.lastError().text());
        return;
    }

    refreshTable();
    HistoryRepository::logEvent(m_currentUser.id,
                                QStringLiteral("新增医生：%1（%2）").arg(dialog.doctorName(), dialog.employeeNo()));
}

void DoctorWidget::removeDoctor()
{
    const QModelIndex index = m_table->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("请先选择一条医生记录。"));
        return;
    }

    const QSqlRecord record = m_model->record(index.row());
    const QString id = record.value(QStringLiteral("ID")).toString();
    const QString name = record.value(QStringLiteral("NAME")).toString();

    if (QMessageBox::question(this, QStringLiteral("确认删除"),
                              QStringLiteral("确定删除医生“%1”吗？").arg(name),
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral("DELETE FROM `doctor` WHERE `ID` = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"), query.lastError().text());
        return;
    }

    refreshTable();
    HistoryRepository::logEvent(m_currentUser.id, QStringLiteral("删除医生：%1").arg(name));
}
