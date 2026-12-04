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

// 主窗口：所有页面都放进 QStackedWidget，工具栏用代码构建
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void handleLoginSuccess(const UserInfo &user);
    void showLogin();
    void showWelcome();
    void openPatientPage();
    void openDoctorPage();
    void openDepartmentPage();
    void openHistoryPage();
    void logout();

private:
    void setupPages();
    void setupToolbar();
    void switchPage(QWidget *page, const QString &title);

    QStackedWidget *m_stack;
    LoginWidget *m_loginPage;
    WelcomeWidget *m_welcomePage;
    PatientWidget *m_patientPage;

    QLabel *m_titleLabel;
    QLabel *m_userLabel;
    QAction *m_backAction;
    QAction *m_logoutAction;

    UserInfo m_currentUser;
};

#endif // MAINWINDOW_H
