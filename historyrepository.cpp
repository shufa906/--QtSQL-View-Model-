#include "historyrepository.h"
#include "database.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QUuid>

bool HistoryRepository::logEvent(const QString &userId, const QString &event,
                                 QString *errorMessage)
{
    if (errorMessage)
        errorMessage->clear();

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral(
            "INSERT INTO `history` (`ID`, `USER_ID`, `EVENT`) VALUES (?, ?, ?)"));
    query.addBindValue(QUuid::createUuid().toString(QUuid::WithoutBraces));
    query.addBindValue(userId);
    query.addBindValue(event.left(200));

    if (!query.exec()) {
        // 日志失败不影响主流程，只把错误带回去
        if (errorMessage)
            *errorMessage = query.lastError().text();
        return false;
    }
    return true;
}

