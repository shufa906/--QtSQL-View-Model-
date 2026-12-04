#include "patientrepository.h"
#include "database.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {
QString escapeLike(const QString &text)
{
    QString value = text;
    value.replace(QLatin1Char('\''), QLatin1String("''"));
    return value;
}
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
