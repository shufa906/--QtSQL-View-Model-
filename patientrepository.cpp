#include "patientrepository.h"
#include "database.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QDate>
#include <QUuid>

namespace {
QString escapeLike(const QString &text)
{
    QString value = text;
    value.replace(QLatin1Char('\''), QLatin1String("''"));
    return value;
}
}

QString PatientRepository::newId()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

bool PatientRepository::insertPatient(const QVariantMap &values, QString *errorMessage)
{
    if (errorMessage)
        errorMessage->clear();

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral(
            "INSERT INTO `patient` "
            "(`ID`, `ID_CARD`, `NAME`, `SEX`, `DOB`, `HEIGHT`, `WEIGHT`, `MOBILEPHONE`, `AGE`) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)"));
    query.addBindValue(values.value(QStringLiteral("ID")).toString());
    query.addBindValue(values.value(QStringLiteral("ID_CARD")).toString());
    query.addBindValue(values.value(QStringLiteral("NAME")).toString());
    query.addBindValue(values.value(QStringLiteral("SEX")).toInt());
    query.addBindValue(values.value(QStringLiteral("DOB")).toDate());
    query.addBindValue(values.value(QStringLiteral("HEIGHT")).toDouble());
    query.addBindValue(values.value(QStringLiteral("WEIGHT")).toDouble());
    query.addBindValue(values.value(QStringLiteral("MOBILEPHONE")).toString());
    query.addBindValue(values.value(QStringLiteral("AGE")).toInt());

    if (!query.exec()) {
        if (errorMessage)
            *errorMessage = QStringLiteral("新增患者失败：%1").arg(query.lastError().text());
        return false;
    }
    return true;
}

bool PatientRepository::updatePatient(const QString &id, const QVariantMap &values,
                                      QString *errorMessage)
{
    if (errorMessage)
        errorMessage->clear();

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral(
            "UPDATE `patient` SET `ID_CARD` = ?, `NAME` = ?, `SEX` = ?, `DOB` = ?, "
            "`HEIGHT` = ?, `WEIGHT` = ?, `MOBILEPHONE` = ?, `AGE` = ? WHERE `ID` = ?"));
    query.addBindValue(values.value(QStringLiteral("ID_CARD")).toString());
    query.addBindValue(values.value(QStringLiteral("NAME")).toString());
    query.addBindValue(values.value(QStringLiteral("SEX")).toInt());
    query.addBindValue(values.value(QStringLiteral("DOB")).toDate());
    query.addBindValue(values.value(QStringLiteral("HEIGHT")).toDouble());
    query.addBindValue(values.value(QStringLiteral("WEIGHT")).toDouble());
    query.addBindValue(values.value(QStringLiteral("MOBILEPHONE")).toString());
    query.addBindValue(values.value(QStringLiteral("AGE")).toInt());
    query.addBindValue(id);

    if (!query.exec()) {
        if (errorMessage)
            *errorMessage = QStringLiteral("修改患者失败：%1").arg(query.lastError().text());
        return false;
    }

    if (query.numRowsAffected() == 0) {
        if (errorMessage)
            *errorMessage = QStringLiteral("修改失败：记录可能已被删除。");
        return false;
    }
    return true;
}

bool PatientRepository::deletePatient(const QString &id, QString *errorMessage)
{
    if (errorMessage)
        errorMessage->clear();

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral("DELETE FROM `patient` WHERE `ID` = ?"));
    query.addBindValue(id);

    if (!query.exec()) {
        if (errorMessage)
            *errorMessage = QStringLiteral("删除患者失败：%1").arg(query.lastError().text());
        return false;
    }
    if (query.numRowsAffected() == 0) {
        if (errorMessage)
            *errorMessage = QStringLiteral("删除失败：记录不存在。");
        return false;
    }
    return true;
}

bool PatientRepository::idCardExists(const QString &idCard, const QString &excludeId,
                                     QString *errorMessage)
{
    if (errorMessage)
        errorMessage->clear();

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral(
            "SELECT COUNT(*) FROM `patient` WHERE `ID_CARD` = ? AND `ID` <> ?"));
    query.addBindValue(idCard);
    query.addBindValue(excludeId);

    if (!query.exec() || !query.next()) {
        if (errorMessage)
            *errorMessage = QStringLiteral("校验身份证号失败：%1").arg(query.lastError().text());
        return false;
    }
    return query.value(0).toInt() > 0;
}

int PatientRepository::countByKeyword(const QString &keyword, QString *errorMessage)
{
    if (errorMessage)
        errorMessage->clear();

    QSqlQuery query(Database::instance().connection());
    if (keyword.trimmed().isEmpty()) {
        query.prepare(QStringLiteral("SELECT COUNT(*) FROM `patient`"));
    } else {
        query.prepare(QStringLiteral(
                "SELECT COUNT(*) FROM `patient` WHERE `NAME` LIKE ? "
                "OR `ID_CARD` LIKE ? OR `MOBILEPHONE` LIKE ?"));
        const QString like = QStringLiteral("%%%1%%").arg(keyword.trimmed());
        query.addBindValue(like);
        query.addBindValue(like);
        query.addBindValue(like);
    }

    if (!query.exec() || !query.next()) {
        if (errorMessage)
            *errorMessage = QStringLiteral("查询记录失败：%1").arg(query.lastError().text());
        return -1;
    }
    return query.value(0).toInt();
}

QString PatientRepository::buildFilter(const QString &keyword)
{
    const QString value = escapeLike(keyword.trimmed());
    if (value.isEmpty())
        return QString();

    return QStringLiteral("`NAME` LIKE '%%1%' OR `ID_CARD` LIKE '%%1%' OR `MOBILEPHONE` LIKE '%%1%'")
            .arg(value);
}


