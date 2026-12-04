#ifndef DOCTORWIDGET_H
#define DOCTORWIDGET_H

#include <QWidget>
#include "userrepository.h"

class QSqlRelationalTableModel;
class QTableView;
class QLabel;

// 医生管理（选做）：科室用 QSqlRelationalTableModel 做外键关联显示
class DoctorWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DoctorWidget(QWidget *parent = nullptr);

    void setCurrentUser(const UserInfo &user);

private slots:
    void addDoctor();
    void removeDoctor();
    void refreshTable();

private:
    void setupUi();
    void setupModel();

    QTableView *m_table;
    QSqlRelationalTableModel *m_model;
    QLabel *m_statusLabel;
    UserInfo m_currentUser;
};

#endif // DOCTORWIDGET_H
