#include "patientdialog.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QSpinBox>
#include <QVBoxLayout>

PatientDialog::PatientDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("患者信息"));
    setModal(true);
    resize(380, 420);

    m_idCardEdit = new QLineEdit(this);
    m_idCardEdit->setMaxLength(18);
    m_idCardEdit->setPlaceholderText(QStringLiteral("18 位身份证号"));

    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setMaxLength(30);

    m_sexCombo = new QComboBox(this);
    m_sexCombo->addItem(QStringLiteral("男"), 1);
    m_sexCombo->addItem(QStringLiteral("女"), 0);

    m_dobEdit = new QDateEdit(this);
    m_dobEdit->setCalendarPopup(true);
    m_dobEdit->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    m_dobEdit->setDate(QDate(1990, 1, 1));
    m_dobEdit->setMinimumDate(QDate(1900, 1, 1));
    m_dobEdit->setMaximumDate(QDate::currentDate());

    m_heightSpin = new QDoubleSpinBox(this);
    m_heightSpin->setRange(30.0, 250.0);
    m_heightSpin->setDecimals(1);
    m_heightSpin->setSuffix(QStringLiteral(" cm"));
    m_heightSpin->setValue(170.0);

    m_weightSpin = new QDoubleSpinBox(this);
    m_weightSpin->setRange(2.0, 200.0);
    m_weightSpin->setDecimals(1);
    m_weightSpin->setSuffix(QStringLiteral(" kg"));
    m_weightSpin->setValue(60.0);

    m_mobileEdit = new QLineEdit(this);
    m_mobileEdit->setMaxLength(11);
    m_mobileEdit->setPlaceholderText(QStringLiteral("11 位手机号"));

    m_ageSpin = new QSpinBox(this);
    m_ageSpin->setRange(0, 150);

    QFormLayout *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight);
    form->setSpacing(12);
    form->addRow(QStringLiteral("身份证号 *："), m_idCardEdit);
    form->addRow(QStringLiteral("姓名 *："), m_nameEdit);
    form->addRow(QStringLiteral("性别："), m_sexCombo);
    form->addRow(QStringLiteral("出生日期："), m_dobEdit);
    form->addRow(QStringLiteral("身高："), m_heightSpin);
    form->addRow(QStringLiteral("体重："), m_weightSpin);
    form->addRow(QStringLiteral("手机号 *："), m_mobileEdit);
    form->addRow(QStringLiteral("年龄："), m_ageSpin);

    QLabel *tip = new QLabel(QStringLiteral("带 * 的字段为必填项"), this);
    tip->setStyleSheet(QStringLiteral("color:#95a5a6;font-size:12px;"));

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("保存"));
    buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 20, 24, 16);
    layout->addLayout(form);
    layout->addWidget(tip);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &PatientDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_dobEdit, &QDateEdit::dateChanged, this, &PatientDialog::updateAgeFromBirthday);
}

void PatientDialog::setPatient(const QVariantMap &data)
{
    m_id = data.value(QStringLiteral("ID")).toString();
    m_idCardEdit->setText(data.value(QStringLiteral("ID_CARD")).toString());
    m_nameEdit->setText(data.value(QStringLiteral("NAME")).toString());

    const int sex = data.value(QStringLiteral("SEX")).toInt();
    m_sexCombo->setCurrentIndex(m_sexCombo->findData(sex) < 0 ? 0 : m_sexCombo->findData(sex));

    QDate dob = QDate::fromString(data.value(QStringLiteral("DOB")).toString(), Qt::ISODate);
    if (dob.isValid())
        m_dobEdit->setDate(dob);

    m_heightSpin->setValue(data.value(QStringLiteral("HEIGHT")).toDouble());
    m_weightSpin->setValue(data.value(QStringLiteral("WEIGHT")).toDouble());
    m_mobileEdit->setText(data.value(QStringLiteral("MOBILEPHONE")).toString());
    m_ageSpin->setValue(data.value(QStringLiteral("AGE")).toInt());

    if (!m_id.isEmpty()) {
        setWindowTitle(QStringLiteral("修改患者信息"));
        updateAgeFromBirthday();
    }
}

void PatientDialog::setReadOnly(bool readOnly)
{
    m_idCardEdit->setReadOnly(readOnly);
    m_nameEdit->setEnabled(!readOnly);
    m_sexCombo->setEnabled(!readOnly);
    m_dobEdit->setEnabled(!readOnly);
    m_heightSpin->setReadOnly(readOnly);
    m_weightSpin->setReadOnly(readOnly);
    m_mobileEdit->setReadOnly(readOnly);
    m_ageSpin->setReadOnly(readOnly);
}

void PatientDialog::updateAgeFromBirthday()
{
    if (!m_dobEdit->date().isValid())
        return;
    const int age = QDate::currentDate().year() - m_dobEdit->date().year()
            - (QDate::currentDate().dayOfYear() < m_dobEdit->date().dayOfYear() ? 1 : 0);
    m_ageSpin->setValue(qMax(0, age));
}

QVariantMap PatientDialog::patientData() const
{
    QVariantMap map;
    map.insert(QStringLiteral("ID"), m_id);
    map.insert(QStringLiteral("ID_CARD"), m_idCardEdit->text().trimmed().toUpper());
    map.insert(QStringLiteral("NAME"), m_nameEdit->text().trimmed());
    map.insert(QStringLiteral("SEX"), m_sexCombo->currentData().toInt());
    map.insert(QStringLiteral("DOB"), m_dobEdit->date());
    map.insert(QStringLiteral("HEIGHT"), m_heightSpin->value());
    map.insert(QStringLiteral("WEIGHT"), m_weightSpin->value());
    map.insert(QStringLiteral("MOBILEPHONE"), m_mobileEdit->text().trimmed());
    map.insert(QStringLiteral("AGE"), m_ageSpin->value());
    return map;
}

void PatientDialog::accept()
{
    const QString idCard = m_idCardEdit->text().trimmed();
    const QString name = m_nameEdit->text().trimmed();
    const QString mobile = m_mobileEdit->text().trimmed();

    if (name.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("校验失败"), QStringLiteral("患者姓名不能为空。"));
        m_nameEdit->setFocus();
        return;
    }

    QRegularExpression idCardReg(QStringLiteral("^(\\d{17}[0-9Xx]|\\d{15})$"));
    if (!idCardReg.match(idCard).hasMatch()) {
        QMessageBox::warning(this, QStringLiteral("校验失败"),
                             QStringLiteral("身份证号格式不正确，应为 15 位或 18 位。"));
        m_idCardEdit->setFocus();
        return;
    }

    QRegularExpression mobileReg(QStringLiteral("^1[3-9]\\d{9}$"));
    if (!mobileReg.match(mobile).hasMatch()) {
        QMessageBox::warning(this, QStringLiteral("校验失败"),
                             QStringLiteral("手机号格式不正确，应为 11 位数字。"));
        m_mobileEdit->setFocus();
        return;
    }

    if (m_heightSpin->value() <= 0 || m_weightSpin->value() <= 0) {
        QMessageBox::warning(this, QStringLiteral("校验失败"),
                             QStringLiteral("身高、体重必须大于 0。"));
        return;
    }

    QDialog::accept();
}


