#include "connectiondialog.h"
#include "database.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

ConnectionDialog::ConnectionDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("数据库连接设置"));
    setModal(true);
    resize(420, 260);

    m_hostEdit = new QLineEdit(this);
    m_portEdit = new QLineEdit(this);
    m_dbEdit = new QLineEdit(this);
    m_userEdit = new QLineEdit(this);
    m_pwdEdit = new QLineEdit(this);
    m_pwdEdit->setEchoMode(QLineEdit::Password);

    m_errorLabel = new QLabel(this);
    m_errorLabel->setWordWrap(true);
    m_errorLabel->setStyleSheet(QStringLiteral("color:#c0392b;"));

    QFormLayout *form = new QFormLayout;
    form->addRow(QStringLiteral("主机："), m_hostEdit);
    form->addRow(QStringLiteral("端口："), m_portEdit);
    form->addRow(QStringLiteral("数据库名："), m_dbEdit);
    form->addRow(QStringLiteral("用户名："), m_userEdit);
    form->addRow(QStringLiteral("密码："), m_pwdEdit);

    QPushButton *testButton = new QPushButton(QStringLiteral("测试连接"), this);
    QPushButton *okButton = new QPushButton(QStringLiteral("保存并连接"), this);
    okButton->setDefault(true);
    QPushButton *cancelButton = new QPushButton(QStringLiteral("退出"), this);

    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addWidget(testButton);
    buttons->addStretch();
    buttons->addWidget(cancelButton);
    buttons->addWidget(okButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(form);
    mainLayout->addWidget(m_errorLabel);
    mainLayout->addLayout(buttons);

    loadConfig();

    connect(testButton, &QPushButton::clicked, this, &ConnectionDialog::testConnection);
    connect(okButton, &QPushButton::clicked, this, &ConnectionDialog::saveAndAccept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void ConnectionDialog::loadConfig()
{
    m_hostEdit->setText(Database::config(QStringLiteral("host"), QStringLiteral("127.0.0.1")));
    m_portEdit->setText(Database::config(QStringLiteral("port"), QStringLiteral("3306")));
    m_dbEdit->setText(Database::config(QStringLiteral("name"), QStringLiteral("hospital")));
    m_userEdit->setText(Database::config(QStringLiteral("user"), QStringLiteral("root")));
    m_pwdEdit->setText(Database::config(QStringLiteral("password"), QStringLiteral("123456")));
}

void ConnectionDialog::setErrorText(const QString &text)
{
    m_errorLabel->setText(text);
}

void ConnectionDialog::testConnection()
{
    Database::setConfig(QStringLiteral("host"), m_hostEdit->text().trimmed());
    Database::setConfig(QStringLiteral("port"), m_portEdit->text().trimmed());
    Database::setConfig(QStringLiteral("name"), m_dbEdit->text().trimmed());
    Database::setConfig(QStringLiteral("user"), m_userEdit->text().trimmed());
    Database::setConfig(QStringLiteral("password"), m_pwdEdit->text());

    QString error;
    if (Database::instance().open(&error)) {
        m_errorLabel->setStyleSheet(QStringLiteral("color:#1e8449;"));
        m_errorLabel->setText(QStringLiteral("连接成功，数据库已就绪。"));
    } else {
        m_errorLabel->setStyleSheet(QStringLiteral("color:#c0392b;"));
        m_errorLabel->setText(error);
    }
}

void ConnectionDialog::saveAndAccept()
{
    Database::setConfig(QStringLiteral("host"), m_hostEdit->text().trimmed());
    Database::setConfig(QStringLiteral("port"), m_portEdit->text().trimmed());
    Database::setConfig(QStringLiteral("name"), m_dbEdit->text().trimmed());
    Database::setConfig(QStringLiteral("user"), m_userEdit->text().trimmed());
    Database::setConfig(QStringLiteral("password"), m_pwdEdit->text());

    QString error;
    if (!Database::instance().open(&error)) {
        m_errorLabel->setStyleSheet(QStringLiteral("color:#c0392b;"));
        m_errorLabel->setText(error);
        QMessageBox::warning(this, QStringLiteral("连接失败"), error);
        return;
    }
    accept();
}

bool ConnectionDialog::ensureConnection(QWidget *parent)
{
    QString error;
    if (Database::instance().open(&error))
        return true;

    ConnectionDialog dialog(parent);
    dialog.setErrorText(error);
    return dialog.exec() == QDialog::Accepted;
}
