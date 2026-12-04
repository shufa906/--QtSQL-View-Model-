#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "userrepository.h"

class QStackedWidget;
class QLabel;
class QAction;
class LoginWidget;
class WelcomeWidget;
class PatientWidget;
class DoctorWidget;
class DepartmentWidget;
class HistoryWidget;

// 主窗口：左侧不做菜单，用 QStackedWidget + 工具栏完成页面切换
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void handleLoginSuccess(const UserInfo &user);
    void showWelcome();
    void showLogin();
    void showPatients();
    void showDoctors();
    void showDepartments();
    void showHistory();
    void logout();

private:
    void setupPages();
    void setupToolbar();
    void switchPage(QWidget *page, const QString &title);

    QStackedWidget *m_stack;
    LoginWidget *m_loginPage;
    WelcomeWidget *m_welcomePage;
    PatientWidget *m_patientPage;
    DoctorWidget *m_doctorPage;
    DepartmentWidget *m_departmentPage;
    HistoryWidget *m_historyPage;

    QLabel *m_titleLabel;
    QLabel *m_userLabel;
    QAction *m_backAction;
    QAction *m_logoutAction;

    UserInfo m_currentUser;
};

#endif // MAINWINDOW_H
