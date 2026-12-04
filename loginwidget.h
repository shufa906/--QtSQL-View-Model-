#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>

class QLineEdit;
class QLabel;

// 登录页骨架：先摆控件、定样式，登录动作暂时只做提示
class LoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget *parent = nullptr);

    void clearInputs();

signals:
    // 登录通过后把用户名抛给主窗口，由主窗口决定切到哪一页
    void loginSucceeded(const QString &userName);

private slots:
    void doLogin();
    void doRegister();

private:
    QLineEdit *m_userEdit;
    QLineEdit *m_passwordEdit;
    QLabel *m_hintLabel;
};

#endif // LOGINWIDGET_H
