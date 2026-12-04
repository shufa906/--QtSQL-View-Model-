#ifndef CONNECTIONDIALOG_H
#define CONNECTIONDIALOG_H

#include <QDialog>

class QLineEdit;
class QLabel;

// 数据库连接参数设置，连接失败时给用户一个补救入口
class ConnectionDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ConnectionDialog(QWidget *parent = nullptr);

    static bool ensureConnection(QWidget *parent = nullptr);

    void setErrorText(const QString &text);

private slots:
    void testConnection();
    void saveAndAccept();

private:
    void loadConfig();

    QLineEdit *m_hostEdit;
    QLineEdit *m_portEdit;
    QLineEdit *m_dbEdit;
    QLineEdit *m_userEdit;
    QLineEdit *m_pwdEdit;
    QLabel *m_errorLabel;
};

#endif // CONNECTIONDIALOG_H
