#ifndef HISTORYWIDGET_H
#define HISTORYWIDGET_H

#include <QWidget>

class QSqlQueryModel;
class QTableView;
class QLabel;

// 操作记录页（选做）：只读展示登录与增删改查日志
class HistoryWidget : public QWidget
{
    Q_OBJECT
public:
    explicit HistoryWidget(QWidget *parent = nullptr);

public slots:
    void refresh();

private:
    QSqlQueryModel *m_model;
    QTableView *m_table;
    QLabel *m_statusLabel;
};

#endif // HISTORYWIDGET_H
