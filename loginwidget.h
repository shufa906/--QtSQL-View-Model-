#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include "userrepository.h"

class QLineEdit;
class QLabel;

// 登录页：账号校验、注册入口都在这里
class LoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget *parent = nullptr);

    void clearInputs();

signals:
    void loginSucceeded(const UserInfo &user);

private slots:
    void doLogin();
    void doRegister();

private:
    QLineEdit *m_userEdit;
    QLineEdit *m_passwordEdit;
    QLabel *m_hintLabel;
};

#endif // LOGINWIDGET_H
