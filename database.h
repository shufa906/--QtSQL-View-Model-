#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QSqlDatabase>

// 数据库单例：负责连接 MySQL，并保证首次运行时表结构存在
class Database
{
public:
    static Database &instance();

    bool open(QString *errorMessage = nullptr);
    void close();
    bool isOpen() const;
    QSqlDatabase connection() const;
    QString lastError() const;

    static QString config(const QString &key, const QString &defaultValue = QString());
    static void setConfig(const QString &key, const QString &value);
    static void clearConfig();

private:
    Database();
    Database(const Database &) = delete;
    Database &operator=(const Database &) = delete;

    bool createTableIfNeeded(QString *errorMessage);

    QString m_lastError;
};

#endif // DATABASE_H
