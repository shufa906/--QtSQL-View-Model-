#ifndef PATIENTREPOSITORY_H
#define PATIENTREPOSITORY_H

#include <QString>
#include <QVariantMap>

// 患者数据的访问层。界面不直接拼 SQL，统一走这里，
// 方便对字段校验、影响行数和错误信息做集中处理。
class PatientRepository
{
public:
    static QString newId();

    static bool insertPatient(const QVariantMap &values, QString *errorMessage = nullptr);

    static bool updatePatient(const QString &id, const QVariantMap &values,
                              QString *errorMessage = nullptr);

    static bool deletePatient(const QString &id, QString *errorMessage = nullptr);

    static bool idCardExists(const QString &idCard, const QString &excludeId,
                             QString *errorMessage = nullptr);

    // 通用查询：用 QSqlQuery 统计命中的记录数
    static int countByKeyword(const QString &keyword, QString *errorMessage = nullptr);

    // 把关键字转换成 QSqlTableModel 可用的 WHERE 子句
    static QString buildFilter(const QString &keyword);
};

#endif // PATIENTREPOSITORY_H
