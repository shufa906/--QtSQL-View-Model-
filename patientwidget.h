#ifndef PATIENTWIDGET_H
#define PATIENTWIDGET_H

#include <QWidget>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include "userrepository.h"

class QLineEdit;
class QLabel;
class QTableView;

// 在 QSqlTableModel 基础上做显示层的格式化：性别 1/0 显示为男/女，
// 日期统一成 yyyy-MM-dd，身高体量保留一位小数
class PatientTableModel : public QSqlTableModel
{
    Q_OBJECT
public:
    PatientTableModel(QObject *parent, QSqlDatabase db);

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
};

// 患者管理页：列表 + 查询 + 增删改
class PatientWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PatientWidget(QWidget *parent = nullptr);

    void setCurrentUser(const UserInfo &user);
    void refresh();

private slots:
    void onSearch();
    void onResetSearch();
    void onAddPatient();
    void onEditPatient();
    void onDeletePatient();
    void onSubmitTableChanges();

private:
    void setupUi();
    void setupModel();
    void reload(const QString &filter);
    void updateStatus(int matchedRows);
    int selectedRow() const;
    QVariantMap recordToMap(int row) const;

    QLineEdit *m_searchEdit;
    QTableView *m_table;
    QSqlTableModel *m_model;
    QLabel *m_statusLabel;
    UserInfo m_currentUser;
    QString m_activeFilter;
};

#endif // PATIENTWIDGET_H
