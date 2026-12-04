#include "patientdelegate.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSpinBox>

namespace {
enum PatientColumn {
    ColumnId = 0,
    ColumnIdCard,
    ColumnName,
    ColumnSex,
    ColumnDob,
    ColumnHeight,
    ColumnWeight,
    ColumnMobile,
    ColumnAge,
    ColumnCreated
};
}

PatientDelegate::PatientDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QWidget *PatientDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                       const QModelIndex &index) const
{
    switch (index.column()) {
    case ColumnSex: {
        QComboBox *editor = new QComboBox(parent);
        editor->addItem(QStringLiteral("男"), 1);
        editor->addItem(QStringLiteral("女"), 0);
        return editor;
    }
    case ColumnDob: {
        QDateEdit *editor = new QDateEdit(parent);
        editor->setCalendarPopup(true);
        editor->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
        editor->setMaximumDate(QDate::currentDate());
        editor->setMinimumDate(QDate(1900, 1, 1));
        return editor;
    }
    case ColumnHeight:
    case ColumnWeight: {
        QDoubleSpinBox *editor = new QDoubleSpinBox(parent);
        editor->setRange(0.0, 300.0);
        editor->setDecimals(1);
        editor->setSingleStep(1.0);
        editor->setSuffix(QStringLiteral(" kg"));
        return editor;
    }
    case ColumnMobile: {
        QLineEdit *editor = new QLineEdit(parent);
        QRegularExpression reg(QStringLiteral("^1[3-9][0-9]{9}$"));
        editor->setValidator(new QRegularExpressionValidator(reg, editor));
        editor->setMaxLength(11);
        return editor;
    }
    case ColumnAge: {
        QSpinBox *editor = new QSpinBox(parent);
        editor->setRange(0, 150);
        return editor;
    }
    default:
        break;
    }
    return QStyledItemDelegate::createEditor(parent, option, index);
}

void PatientDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    const QVariant value = index.data(Qt::EditRole);

    switch (index.column()) {
    case ColumnSex: {
        QComboBox *combo = qobject_cast<QComboBox *>(editor);
        if (combo) {
            int position = combo->findData(value.toInt());
            if (position < 0)
                position = 0;
            combo->setCurrentIndex(position);
        }
        break;
    }
    case ColumnDob: {
        QDateEdit *dateEdit = qobject_cast<QDateEdit *>(editor);
        if (dateEdit) {
            QDate date = QDate::fromString(value.toString(), Qt::ISODate);
            if (!date.isValid())
                date = QDate::fromString(value.toString(), QStringLiteral("yyyy-MM-dd"));
            if (!date.isValid())
                date = QDate(1990, 1, 1);
            dateEdit->setDate(date);
        }
        break;
    }
    case ColumnHeight:
    case ColumnWeight: {
        QDoubleSpinBox *spin = qobject_cast<QDoubleSpinBox *>(editor);
        if (spin)
            spin->setValue(value.toDouble());
        break;
    }
    case ColumnAge: {
        QSpinBox *spin = qobject_cast<QSpinBox *>(editor);
        if (spin)
            spin->setValue(value.toInt());
        break;
    }
    case ColumnMobile: {
        QLineEdit *lineEdit = qobject_cast<QLineEdit *>(editor);
        if (lineEdit)
            lineEdit->setText(value.toString());
        break;
    }
    default:
        QStyledItemDelegate::setEditorData(editor, index);
        break;
    }
}

void PatientDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                   const QModelIndex &index) const
{
    switch (index.column()) {
    case ColumnSex: {
        QComboBox *combo = qobject_cast<QComboBox *>(editor);
        if (combo)
            model->setData(index, combo->currentData().toInt(), Qt::EditRole);
        break;
    }
    case ColumnDob: {
        QDateEdit *dateEdit = qobject_cast<QDateEdit *>(editor);
        if (dateEdit)
            model->setData(index, dateEdit->date().toString(Qt::ISODate), Qt::EditRole);
        break;
    }
    case ColumnHeight:
    case ColumnWeight: {
        QDoubleSpinBox *spin = qobject_cast<QDoubleSpinBox *>(editor);
        if (spin)
            model->setData(index, spin->value(), Qt::EditRole);
        break;
    }
    case ColumnAge: {
        QSpinBox *spin = qobject_cast<QSpinBox *>(editor);
        if (spin)
            model->setData(index, spin->value(), Qt::EditRole);
        break;
    }
    case ColumnMobile: {
        QLineEdit *lineEdit = qobject_cast<QLineEdit *>(editor);
        if (lineEdit)
            model->setData(index, lineEdit->text().trimmed(), Qt::EditRole);
        break;
    }
    default:
        QStyledItemDelegate::setModelData(editor, model, index);
        break;
    }
}

void PatientDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                                           const QModelIndex &index) const
{
    Q_UNUSED(index);
    editor->setGeometry(option.rect);
}
