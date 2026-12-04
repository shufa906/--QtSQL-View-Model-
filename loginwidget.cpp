#include "loginwidget.h"
#include "database.h"

#include <QDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

namespace {

class RegisterDialog : public QDialog
{
public:
    explicit RegisterDialog(QWidget *parent = nullptr) : QDialog(parent)
    {
        setWindowTitle(QStringLiteral("注册新用户"));
        setModal(true);
        resize(360, 240);

        m_fullNameEdit = new QLineEdit(this);
        m_userNameEdit = new QLineEdit(this);
        m_passwordEdit = new QLineEdit(this);
        m_passwordEdit->setEchoMode(QLineEdit::Password);
        m_confirmEdit = new QLineEdit(this);
        m_confirmEdit->setEchoMode(QLineEdit::Password);

        QFormLayout *form = new QFormLayout;
        form->addRow(QStringLiteral("姓名："), m_fullNameEdit);
        form->addRow(QStringLiteral("用户名："), m_userNameEdit);
        form->addRow(QStringLiteral("密码："), m_passwordEdit);
        form->addRow(QStringLiteral("确认密码："), m_confirmEdit);

        QPushButton *okButton = new QPushButton(QStringLiteral("注册"), this);
        QPushButton *cancelButton = new QPushButton(QStringLiteral("取消"), this);
        QHBoxLayout *buttons = new QHBoxLayout;
        buttons->addStretch();
        buttons->addWidget(cancelButton);
        buttons->addWidget(okButton);

        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->addLayout(form);
        layout->addLayout(buttons);

        connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
        connect(okButton, &QPushButton::clicked, this, &RegisterDialog::submit);
    }

private:
    void submit()
    {
        const QString fullName = m_fullNameEdit->text().trimmed();
        const QString userName = m_userNameEdit->text().trimmed();
        const QString password = m_passwordEdit->text();
        const QString confirm = m_confirmEdit->text();

        if (fullName.isEmpty() || userName.isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("姓名和用户名不能为空。"));
            return;
        }
        if (userName.length() < 3) {
            QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("用户名至少 3 个字符。"));
            return;
        }
        if (password.length() < 6) {
            QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("密码至少 6 位。"));
            return;
        }
        if (password != confirm) {
            QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("两次输入的密码不一致。"));
            return;
        }

        QString error;
        if (UserRepository::userNameExists(userName, &error)) {
            QMessageBox::warning(this, QStringLiteral("提示"),
                                 QStringLiteral("用户名已存在：%1").arg(userName));
            return;
        }
        if (!error.isEmpty()) {
            QMessageBox::critical(this, QStringLiteral("注册失败"), error);
            return;
        }
        if (!UserRepository::registerUser(fullName, userName, password, &error)) {
            QMessageBox::critical(this, QStringLiteral("注册失败"), error);
            return;
        }

        QMessageBox::information(this, QStringLiteral("注册成功"),
                                 QStringLiteral("账号 %1 已创建，请返回登录。").arg(userName));
        accept();
    }

    QLineEdit *m_fullNameEdit;
    QLineEdit *m_userNameEdit;
    QLineEdit *m_passwordEdit;
    QLineEdit *m_confirmEdit;
};

}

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

    m_hintLabel = new QLabel(this);
    m_hintLabel->setAlignment(Qt::AlignCenter);
    m_hintLabel->setStyleSheet(QStringLiteral("color:#95a5a6;font-size:12px;"));
    m_hintLabel->setText(QStringLiteral("已连接：%1@%2/%3　默认账号 admin / 123456")
                                 .arg(Database::config(QStringLiteral("user"), QStringLiteral("root")))
                                 .arg(Database::config(QStringLiteral("host"), QStringLiteral("127.0.0.1")))
                                 .arg(Database::config(QStringLiteral("name"), QStringLiteral("hospital"))));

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
    const QString userName = m_userEdit->text().trimmed();
    const QString password = m_passwordEdit->text();

    if (userName.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("用户名和密码不能为空。"));
        return;
    }

    UserInfo user;
    QString error;
    if (!UserRepository::login(userName, password, &user, &error)) {
        if (!error.isEmpty()) {
            QMessageBox::critical(this, QStringLiteral("登录异常"), error);
        } else {
            QMessageBox::warning(this, QStringLiteral("登录失败"),
                                 QStringLiteral("用户名或密码错误，请重新输入。"));
            m_passwordEdit->selectAll();
            m_passwordEdit->setFocus();
        }
        return;
    }

    emit loginSucceeded(user);
}

void LoginWidget::doRegister()
{
    RegisterDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        m_userEdit->setFocus();
    }
}
