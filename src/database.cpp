#include "database.hpp"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DatabaseManager::DatabaseManager() {}

bool DatabaseManager::init() {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("history.db");

    if (!m_db.open()) {
        qDebug() << "DB error:" << m_db.lastError().text();
        return false;
    }

    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS screenshots ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "date TEXT, "
               "path TEXT)");
    return true;
}

void DatabaseManager::addHistory(const QString &filePath) {
    QSqlQuery query;
    query.prepare("INSERT INTO screenshots (date, path) VALUES (:date, :path)");
    query.bindValue(":date", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    query.bindValue(":path", filePath);
    query.exec();
}
