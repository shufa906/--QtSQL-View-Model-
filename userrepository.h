#ifndef USERREPOSITORY_H
#define USERREPOSITORY_H

#include <QString>

struct UserInfo
{
    QString id;
    QString fullName;
    QString userName;

    bool isValid() const { return !id.isEmpty(); }
};

// 用户表的访问层：登录、注册，全部通过 QSqlQuery 参数绑定完成
class UserRepository
{
public:
    static bool login(const QString &userName, const QString &password,
                      UserInfo *user, QString *errorMessage = nullptr);

    static bool userNameExists(const QString &userName, QString *errorMessage = nullptr);

    static bool registerUser(const QString &fullName, const QString &userName,
                             const QString &password, QString *errorMessage = nullptr);
};

#endif // USERREPOSITORY_H
