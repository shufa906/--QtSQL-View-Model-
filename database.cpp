#include "database.h"

#include <QSettings>
#include <QSqlError>
#include <QSqlQuery>
#include <QUuid>
#include <QStringList>

namespace {
const QString kConnectionName = QStringLiteral("hospital_conn");

QStringList tableStatements()
{
    QStringList list;

    list << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS `department` ("
        " `ID` VARCHAR(40) NOT NULL,"
        " `NAME` VARCHAR(50) NOT NULL,"
        " PRIMARY KEY (`ID`)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");

    list << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS `doctor` ("
        " `ID` VARCHAR(40) NOT NULL,"
        " `EMPLOYEE_NO` VARCHAR(20) NOT NULL,"
        " `NAME` VARCHAR(30) NOT NULL,"
        " `DEPARTMENT_ID` VARCHAR(40) NULL,"
        " PRIMARY KEY (`ID`),"
        " UNIQUE KEY `UK_DOCTOR_NO` (`EMPLOYEE_NO`),"
        " KEY `FK_DOCTOR_DEPARTMENT` (`DEPARTMENT_ID`),"
        " CONSTRAINT `FK_DOCTOR_DEPARTMENT` FOREIGN KEY (`DEPARTMENT_ID`)"
        "   REFERENCES `department` (`ID`) ON DELETE SET NULL)"
        " ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");

    list << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS `patient` ("
        " `ID` VARCHAR(40) NOT NULL,"
        " `ID_CARD` VARCHAR(20) NOT NULL,"
        " `NAME` VARCHAR(30) NOT NULL,"
        " `SEX` TINYINT NOT NULL DEFAULT 1,"
        " `DOB` DATE NULL,"
        " `HEIGHT` DECIMAL(5,1) NULL,"
        " `WEIGHT` DECIMAL(5,1) NULL,"
        " `MOBILEPHONE` VARCHAR(20) NULL,"
        " `AGE` INT NULL,"
        " `CREATEDTIMESTAMP` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,"
        " PRIMARY KEY (`ID`),"
        " UNIQUE KEY `UK_PATIENT_IDCARD` (`ID_CARD`))"
        " ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");

    list << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS `user` ("
        " `ID` VARCHAR(40) NOT NULL,"
        " `FULLNAME` VARCHAR(30) NOT NULL,"
        " `USERNAME` VARCHAR(30) NOT NULL,"
        " `PASSWORD` VARCHAR(64) NOT NULL,"
        " PRIMARY KEY (`ID`),"
        " UNIQUE KEY `UK_USER_NAME` (`USERNAME`))"
        " ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");

    list << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS `history` ("
        " `ID` VARCHAR(40) NOT NULL,"
        " `USER_ID` VARCHAR(40) NULL,"
        " `EVENT` VARCHAR(200) NOT NULL,"
        " `TIMESTAMP` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,"
        " PRIMARY KEY (`ID`),"
        " KEY `FK_HISTORY_USER` (`USER_ID`))"
        " ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");

    return list;
}
}

Database::Database()
{
}

Database &Database::instance()
{
    static Database db;
    return db;
}

QString Database::config(const QString &key, const QString &defaultValue)
{
    QSettings settings(QStringLiteral("DGUT"), QStringLiteral("HospitalSystem"));
    return settings.value(QStringLiteral("db/") + key, defaultValue).toString();
}

void Database::setConfig(const QString &key, const QString &value)
{
    QSettings settings(QStringLiteral("DGUT"), QStringLiteral("HospitalSystem"));
    settings.setValue(QStringLiteral("db/") + key, value);
}

void Database::clearConfig()
{
    QSettings settings(QStringLiteral("DGUT"), QStringLiteral("HospitalSystem"));
    settings.remove(QStringLiteral("db"));
}

bool Database::open(QString *errorMessage)
{
    m_lastError.clear();

    if (!QSqlDatabase::isDriverAvailable(QStringLiteral("QMYSQL"))) {
        m_lastError = QStringLiteral("当前 Qt 环境未提供 QMYSQL 驱动，无法连接 MySQL。\n"
                                     "可用驱动：%1").arg(QSqlDatabase::drivers().join(QStringLiteral(", ")));
        if (errorMessage)
            *errorMessage = m_lastError;
        return false;
    }

    const QString host = config(QStringLiteral("host"), QStringLiteral("127.0.0.1"));
    const QString dbName = config(QStringLiteral("name"), QStringLiteral("hospital"));
    const int port = config(QStringLiteral("port"), QStringLiteral("3306")).toInt();
    const QString userName = config(QStringLiteral("user"), QStringLiteral("root"));
    const QString password = config(QStringLiteral("password"), QStringLiteral("123456"));

    {
        QSqlDatabase old = QSqlDatabase::database(kConnectionName, false);
        if (old.isValid())
            old.close();
    }

    QSqlDatabase db = QSqlDatabase::contains(kConnectionName)
            ? QSqlDatabase::database(kConnectionName)
            : QSqlDatabase::addDatabase(QStringLiteral("QMYSQL"), kConnectionName);

    db.setHostName(host);
    db.setPort(port);
    db.setDatabaseName(dbName);
    db.setUserName(userName);
    db.setPassword(password);
    db.setConnectOptions(QStringLiteral("MYSQL_OPT_CONNECT_TIMEOUT=5;MYSQL_OPT_READ_TIMEOUT=10"));

    bool opened = db.open();

    // 目标库还没创建时先连上去建库，避免学生第一次运行就要手工建库
    if (!opened && db.lastError().text().contains(QStringLiteral("Unknown database"), Qt::CaseInsensitive)) {
        QSqlDatabase boot = QSqlDatabase::addDatabase(QStringLiteral("QMYSQL"), QStringLiteral("hospital_bootstrap"));
        boot.setHostName(host);
        boot.setPort(port);
        boot.setUserName(userName);
        boot.setPassword(password);
        if (boot.open()) {
            QSqlQuery create(boot);
            create.exec(QStringLiteral("CREATE DATABASE IF NOT EXISTS `%1` DEFAULT CHARACTER SET utf8mb4 "
                                       "COLLATE utf8mb4_general_ci").arg(dbName));
            boot.close();
        }
        boot = QSqlDatabase();
        QSqlDatabase::removeDatabase(QStringLiteral("hospital_bootstrap"));
        opened = db.open();
    }

    if (!opened) {
        m_lastError = QStringLiteral("数据库连接失败：%1\n"
                                     "请检查 MySQL 服务是否已启动、库名/账号/密码是否正确。")
                          .arg(db.lastError().text());
        if (errorMessage)
            *errorMessage = m_lastError;
        return false;
    }

    QSqlQuery charset(db);
    charset.exec(QStringLiteral("SET NAMES utf8mb4"));

    if (!createTableIfNeeded(errorMessage))
        return false;

    return true;
}

void Database::close()
{
    if (QSqlDatabase::contains(kConnectionName)) {
        QSqlDatabase db = QSqlDatabase::database(kConnectionName, false);
        if (db.isValid() && db.isOpen())
            db.close();
    }
}

bool Database::isOpen() const
{
    return QSqlDatabase::contains(kConnectionName)
            && QSqlDatabase::database(kConnectionName, false).isOpen();
}

QSqlDatabase Database::connection() const
{
    return QSqlDatabase::database(kConnectionName, false);
}

QString Database::lastError() const
{
    return m_lastError;
}

bool Database::createTableIfNeeded(QString *errorMessage)
{
    QSqlDatabase db = connection();
    QSqlQuery query(db);

    const QStringList statements = tableStatements();
    for (const QString &sql : statements) {
        if (!query.exec(sql)) {
            m_lastError = QStringLiteral("初始化数据表失败：%1").arg(query.lastError().text());
            if (errorMessage)
                *errorMessage = m_lastError;
            return false;
        }
    }

    // 没有任何账号时补一个默认管理员，保证首次运行能登录
    if (query.exec(QStringLiteral("SELECT COUNT(*) FROM `user`")) && query.next()) {
        if (query.value(0).toInt() == 0) {
            QSqlQuery insert(db);
            insert.prepare(QStringLiteral("INSERT INTO `user` (`ID`,`FULLNAME`,`USERNAME`,`PASSWORD`) "
                                          "VALUES (?,?,?,?)"));
            insert.addBindValue(QUuid::createUuid().toString(QUuid::WithoutBraces));
            insert.addBindValue(QStringLiteral("系统管理员"));
            insert.addBindValue(QStringLiteral("admin"));
            insert.addBindValue(QStringLiteral("123456"));
            insert.exec();
        }
    }

    return true;
}
