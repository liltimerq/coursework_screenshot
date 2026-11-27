#pragma once
#include <QSqlDatabase>
#include <QString>
#include <QDateTime>

class DatabaseManager {
public:
    DatabaseManager();
    bool init();
    void addHistory(const QString &filePath);
private:
    QSqlDatabase m_db;
};
