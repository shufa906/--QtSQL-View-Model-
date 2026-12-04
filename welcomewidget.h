#ifndef WELCOMEWIDGET_H
#define WELCOMEWIDGET_H

#include <QWidget>

// 功能导航页，四个入口对应四块业务
class WelcomeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit WelcomeWidget(QWidget *parent = nullptr);

signals:
    void patientClicked();
    void doctorClicked();
    void departmentClicked();
    void historyClicked();
};

#endif // WELCOMEWIDGET_H
