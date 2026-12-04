#ifndef PATIENTDELEGATE_H
#define PATIENTDELEGATE_H

#include <QStyledItemDelegate>

class QModelIndex;
class QWidget;

// 自定义代理：在表格里直接编辑性别、出生日期、身高体重、年龄、手机号
class PatientDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit PatientDelegate(QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                              const QModelIndex &index) const override;
};

#endif // PATIENTDELEGATE_H
