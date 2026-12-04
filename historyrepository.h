#ifndef HISTORYREPOSITORY_H
#define HISTORYREPOSITORY_H

#include <QString>

// 操作记录：登录、增删改查都会写一条，便于回溯
class HistoryRepository
{
public:
    static bool logEvent(const QString &userId, const QString &event,
                         QString *errorMessage = nullptr);
};

#endif // HISTORYREPOSITORY_H
