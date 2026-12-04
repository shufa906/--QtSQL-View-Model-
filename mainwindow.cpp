#include "mainwindow.h"
#include "loginwidget.h"
#include "welcomewidget.h"
#include "patientwidget.h"
#include "doctorwidget.h"
#include "departmentwidget.h"
#include "historywidget.h"
#include "historyrepository.h"

#include <QAction>
#include <QLabel>
#include <QMessageBox>
#include <QStackedWidget>
#include <QStatusBar>
#include <QToolBar>
#include <QWidget>

namespace {
const QString kStudentInfo = QStringLiteral("学号：2024414300111　姓名：林家威");
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("医院诊疗系统 — 2024414300111 林家威"));
    resize(1060, 700);

    setupPages();
    setupToolbar();

    m_stack = new QStackedWidget(this);
    m_stack->addWidget(m_loginPage);
    m_stack->addWidget(m_welcomePage);
    m_stack->addWidget(m_patientPage);
    m_stack->addWidget(m_doctorPage);
    m_stack->addWidget(m_departmentPage);
    m_stack->addWidget(m_historyPage);
    setCentralWidget(m_stack);

    statusBar()->showMessage(QStringLiteral("开发者 %1　|　Qt SQL + Model/View 实验").arg(kStudentInfo));

    showLogin();
}

void MainWindow::setupPages()
{
    m_loginPage = new LoginWidget(this);
    m_welcomePage = new WelcomeWidget(this);
    m_patientPage = new PatientWidget(this);
    m_doctorPage = new DoctorWidget(this);
    m_departmentPage = new DepartmentWidget(this);
    m_historyPage = new HistoryWidget(this);

    connect(m_loginPage, &LoginWidget::loginSucceeded, this, &MainWindow::handleLoginSuccess);
    connect(m_welcomePage, &WelcomeWidget::patientClicked, this, &MainWindow::showPatients);
    connect(m_welcomePage, &WelcomeWidget::doctorClicked, this, &MainWindow::showDoctors);
    connect(m_welcomePage, &WelcomeWidget::departmentClicked, this, &MainWindow::showDepartments);
    connect(m_welcomePage, &WelcomeWidget::historyClicked, this, &MainWindow::showHistory);
}

void MainWindow::setupToolbar()
{
    QToolBar *toolbar = addToolBar(QStringLiteral("导航"));
    toolbar->setMovable(false);
    toolbar->setIconSize(QSize(18, 18));
    toolbar->setStyleSheet(QStringLiteral(
            "QToolBar{background:#ffffff;border-bottom:1px solid #e3e8ef;padding:4px 8px;}"
            "QToolButton{padding:4px 10px;}"));

    m_backAction = new QAction(QStringLiteral("← 返回"), this);
    m_logoutAction = new QAction(QStringLiteral("退出登录"), this);

    toolbar->addAction(m_backAction);
    toolbar->addSeparator();

    QWidget *leftSpacer = new QWidget(toolbar);
    leftSpacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolbar->addWidget(leftSpacer);

    m_titleLabel = new QLabel(QStringLiteral("登录"), toolbar);
    m_titleLabel->setStyleSheet(QStringLiteral("font-size:16px;font-weight:600;color:#243b53;"));
    toolbar->addWidget(m_titleLabel);

    QWidget *rightSpacer = new QWidget(toolbar);
    rightSpacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolbar->addWidget(rightSpacer);

    m_userLabel = new QLabel(QStringLiteral("未登录"), toolbar);
    m_userLabel->setStyleSheet(QStringLiteral("color:#7f8c8d;margin-right:12px;"));
    toolbar->addWidget(m_userLabel);

    QLabel *studentLabel = new QLabel(kStudentInfo, toolbar);
    studentLabel->setStyleSheet(QStringLiteral("color:#24527a;margin-right:14px;"));
    toolbar->addWidget(studentLabel);

    toolbar->addAction(m_logoutAction);

    connect(m_backAction, &QAction::triggered, this, &MainWindow::showWelcome);
    connect(m_logoutAction, &QAction::triggered, this, &MainWindow::logout);
}

void MainWindow::switchPage(QWidget *page, const QString &title)
{
    m_stack->setCurrentWidget(page);
    m_titleLabel->setText(title);

    const bool onLogin = (page == m_loginPage);
    m_backAction->setVisible(!onLogin && page != m_welcomePage);
    m_logoutAction->setVisible(!onLogin);
}

void MainWindow::showLogin()
{
    m_currentUser = UserInfo();
    m_userLabel->setText(QStringLiteral("未登录"));
    switchPage(m_loginPage, QStringLiteral("登录"));
    m_loginPage->clearInputs();
}

void MainWindow::handleLoginSuccess(const UserInfo &user)
{
    m_currentUser = user;
    m_userLabel->setText(QStringLiteral("当前用户：%1").arg(user.fullName));

    m_patientPage->setCurrentUser(user);
    m_doctorPage->setCurrentUser(user);
    m_departmentPage->setCurrentUser(user);

    HistoryRepository::logEvent(user.id, QStringLiteral("登录系统"));
    showWelcome();
}

void MainWindow::showWelcome()
{
    if (!m_currentUser.isValid()) {
        showLogin();
        return;
    }
    m_patientPage->refresh();
    switchPage(m_welcomePage, QStringLiteral("欢迎"));
}

void MainWindow::showPatients()
{
    if (!m_currentUser.isValid())
        return;
    m_patientPage->refresh();
    switchPage(m_patientPage, QStringLiteral("患者管理"));
}

void MainWindow::showDoctors()
{
    if (!m_currentUser.isValid())
        return;
    switchPage(m_doctorPage, QStringLiteral("医生管理"));
}

void MainWindow::showDepartments()
{
    if (!m_currentUser.isValid())
        return;
    switchPage(m_departmentPage, QStringLiteral("科室管理"));
}

void MainWindow::showHistory()
{
    if (!m_currentUser.isValid())
        return;
    m_historyPage->refresh();
    switchPage(m_historyPage, QStringLiteral("操作记录"));
}

void MainWindow::logout()
{
    if (QMessageBox::question(this, QStringLiteral("退出登录"),
                              QStringLiteral("确定要退出当前账号吗？"),
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;

    HistoryRepository::logEvent(m_currentUser.id, QStringLiteral("退出登录"));
    showLogin();
}
