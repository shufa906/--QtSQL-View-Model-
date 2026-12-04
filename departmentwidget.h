#ifndef DEPARTMENTWIDGET_H
#define DEPARTMENTWIDGET_H

#include <QWidget>
#include "userrepository.h"

class QSqlTableModel;
class QTableView;
class QLabel;

// 科室管理（选做）
class DepartmentWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DepartmentWidget(QWidget *parent = nullptr);

    void setCurrentUser(const UserInfo &user);

private slots:
    void addDepartment();
    void removeDepartment();
    void refreshTable();

private:
    void setupUi();
    void setupModel();

    QTableView *m_table;
    QSqlTableModel *m_model;
    QLabel *m_statusLabel;
    UserInfo m_currentUser;
};

#endif // DEPARTMENTWIDGET_H
