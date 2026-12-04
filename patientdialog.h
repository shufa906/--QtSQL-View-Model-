#ifndef PATIENTDIALOG_H
#define PATIENTDIALOG_H

#include <QDialog>
#include <QVariantMap>

class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QLineEdit;
class QSpinBox;

// 新增/修改患者共用同一个录入对话框
class PatientDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatientDialog(QWidget *parent = nullptr);

    void setPatient(const QVariantMap &data);
    void setReadOnly(bool readOnly);

    QString patientId() const { return m_id; }
    QVariantMap patientData() const;

protected:
    void accept() override;

private slots:
    void updateAgeFromBirthday();

private:
    QString m_id;
    QLineEdit *m_idCardEdit;
    QLineEdit *m_nameEdit;
    QComboBox *m_sexCombo;
    QDateEdit *m_dobEdit;
    QDoubleSpinBox *m_heightSpin;
    QDoubleSpinBox *m_weightSpin;
    QLineEdit *m_mobileEdit;
    QSpinBox *m_ageSpin;
};

#endif // PATIENTDIALOG_H
