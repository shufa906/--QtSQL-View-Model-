#include "userrepository.h"
#include "database.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QUuid>

bool UserRepository::login(const QString &userName, const QString &password,
                           UserInfo *user, QString *errorMessage)
{
    if (errorMessage)
        errorMessage->clear();
    if (user)
        *user = UserInfo();

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral(
            "SELECT `ID`, `FULLNAME`, `USERNAME` FROM `user` "
            "WHERE `USERNAME` = ? AND `PASSWORD` = ?"));
    query.addBindValue(userName);
    query.addBindValue(password);

    if (!query.exec()) {
        if (errorMessage)
            *errorMessage = QStringLiteral("登录查询失败：%1").arg(query.lastError().text());
        return false;
    }

    if (!query.next())
        return false;

    if (user) {
        user->id = query.value(0).toString();
        user->fullName = query.value(1).toString();
        user->userName = query.value(2).toString();
    }
    return true;
}

bool UserRepository::userNameExists(const QString &userName, QString *errorMessage)
{
    if (errorMessage)
        errorMessage->clear();

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM `user` WHERE `USERNAME` = ?"));
    query.addBindValue(userName);

    if (!query.exec() || !query.next()) {
        if (errorMessage)
            *errorMessage = QStringLiteral("查询用户名失败：%1").arg(query.lastError().text());
        return false;
    }
    return query.value(0).toInt() > 0;
}

bool UserRepository::registerUser(const QString &fullName, const QString &userName,
                                  const QString &password, QString *errorMessage)
{
    if (errorMessage)
        errorMessage->clear();

    QSqlQuery query(Database::instance().connection());
    query.prepare(QStringLiteral(
            "INSERT INTO `user` (`ID`, `FULLNAME`, `USERNAME`, `PASSWORD`) VALUES (?, ?, ?, ?)"));
    query.addBindValue(QUuid::createUuid().toString(QUuid::WithoutBraces));
    query.addBindValue(fullName);
    query.addBindValue(userName);
    query.addBindValue(password);

    if (!query.exec()) {
        if (errorMessage)
            *errorMessage = QStringLiteral("注册失败：%1").arg(query.lastError().text());
        return false;
    }
    return true;
}

