#include "loginwidget.h"
#include "database.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

LoginWidget::LoginWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("loginPage"));

    QLabel *titleLabel = new QLabel(QStringLiteral("欢迎使用诊疗测试系统"), this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(QStringLiteral("font-size:26px;font-weight:600;color:#1f3b57;padding:6px;"));

    QLabel *subTitle = new QLabel(QStringLiteral("请使用医生工作站账号登录"), this);
    subTitle->setAlignment(Qt::AlignCenter);
    subTitle->setStyleSheet(QStringLiteral("color:#7f8c8d;font-size:13px;"));

    m_userEdit = new QLineEdit(this);
    m_userEdit->setPlaceholderText(QStringLiteral("用户名"));
    m_userEdit->setText(QStringLiteral("admin"));
    m_userEdit->setMinimumWidth(260);

    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setPlaceholderText(QStringLiteral("密码"));
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setText(QStringLiteral("123456"));
    m_passwordEdit->setMinimumWidth(260);

    QFormLayout *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight);
    form->setHorizontalSpacing(12);
    form->setVerticalSpacing(14);
    form->addRow(QStringLiteral("用户名："), m_userEdit);
    form->addRow(QStringLiteral("密　码："), m_passwordEdit);

    QPushButton *registerButton = new QPushButton(QStringLiteral("注册"), this);
    QPushButton *loginButton = new QPushButton(QStringLiteral("登 录"), this);
    loginButton->setDefault(true);
    loginButton->setStyleSheet(QStringLiteral(
            "QPushButton{background:#2c7be5;color:white;border:none;border-radius:4px;padding:7px 26px;}"
            "QPushButton:hover{background:#1a68cf;}"));

    registerButton->setMinimumWidth(110);
    loginButton->setMinimumWidth(110);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(registerButton);
    buttonLayout->addSpacing(16);
    buttonLayout->addWidget(loginButton);
    buttonLayout->addStretch();

    m_hintLabel = new QLabel(QStringLiteral("已连接：%1@%2/%3　默认账号 admin / 123456")
                                     .arg(Database::config(QStringLiteral("user"), QStringLiteral("root")))
                                     .arg(Database::config(QStringLiteral("host"), QStringLiteral("127.0.0.1")))
                                     .arg(Database::config(QStringLiteral("name"), QStringLiteral("hospital"))),
                             this);
    m_hintLabel->setAlignment(Qt::AlignCenter);
    m_hintLabel->setStyleSheet(QStringLiteral("color:#95a5a6;font-size:12px;"));

    QVBoxLayout *centerLayout = new QVBoxLayout;
    centerLayout->addStretch();
    centerLayout->addWidget(titleLabel);
    centerLayout->addWidget(subTitle);
    centerLayout->addSpacing(26);
    centerLayout->addLayout(form);
    centerLayout->addSpacing(22);
    centerLayout->addLayout(buttonLayout);
    centerLayout->addSpacing(12);
    centerLayout->addWidget(m_hintLabel);
    centerLayout->addStretch();

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(60, 10, 60, 30);
    root->addLayout(centerLayout);

    connect(loginButton, &QPushButton::clicked, this, &LoginWidget::doLogin);
    connect(registerButton, &QPushButton::clicked, this, &LoginWidget::doRegister);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginWidget::doLogin);
}

void LoginWidget::clearInputs()
{
    m_userEdit->clear();
    m_passwordEdit->clear();
    m_userEdit->setFocus();
}

void LoginWidget::doLogin()
{
    if (m_userEdit->text().trimmed().isEmpty() || m_passwordEdit->text().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("用户名和密码不能为空。"));
        return;
    }

    // 这一阶段还没有数据库，先把用户名交给主窗口验证页面切换是否正常
    emit loginSucceeded(m_userEdit->text().trimmed());
}

void LoginWidget::doRegister()
{
    QMessageBox::information(this, QStringLiteral("注册"),
                             QStringLiteral("注册功能需要写入 user 表，将在登录控制部分实现。"));
}
