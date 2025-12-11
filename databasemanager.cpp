#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QFile>
#include <QDebug>
#include <QStandardPaths>
#include <QDir>


DatabaseManager::DatabaseManager(QObject *parent) : QObject(parent)
{
}

DatabaseManager::~DatabaseManager()
{
    if (m_db.isOpen()) m_db.close();
}

bool DatabaseManager::openDatabase()
{
    QString path = QStringLiteral("assets/restaurant.db");
    // Try to open the DB from the executable folder (qrc provides it but sqlite can't open from qrc directly).
    // We'll copy from resources to writable location if not exists.
    QString writable = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    QDir dir(writable);
    if (!dir.exists()) dir.mkpath(".");
    QString dbFile = dir.filePath("restaurant.db");

    if (!QFile::exists(dbFile)) {
        // copy from resources
        QFile res(":/assets/restaurant.db");
        if (res.exists()) {
            if (res.open(QIODevice::ReadOnly)) {
                QFile out(dbFile);
                if (out.open(QIODevice::WriteOnly)) {
                    out.write(res.readAll());
                    out.close();
                }
                res.close();
            }
        }
    }

    m_db = QSqlDatabase::addDatabase("QSQLITE", "main_connection");
    m_db.setDatabaseName(dbFile);
    if (!m_db.open()) {
        qWarning() << "Cannot open DB:" << m_db.lastError().text();
        return false;
    }

    // Ensure basic tables exist (safety).
    return initializeIfNeeded();
}

bool DatabaseManager::initializeIfNeeded()
{
    QSqlQuery q(m_db);
    // users table
    if (!q.exec("CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT UNIQUE, password TEXT)")) {
        qWarning() << q.lastError().text();
    }
    // tables
    if (!q.exec("CREATE TABLE IF NOT EXISTS tables (id INTEGER PRIMARY KEY, seats INTEGER, description TEXT)")) {
        qWarning() << q.lastError().text();
    }
    // reservations
    if (!q.exec("CREATE TABLE IF NOT EXISTS reservations (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, table_id INTEGER, guests INTEGER, datetime TEXT)")) {
        qWarning() << q.lastError().text();
    }

    // Seed default user and tables if empty
    if (!q.exec("SELECT COUNT(*) FROM users")) return true;
    q.next();
    if (q.value(0).toInt() == 0) {
        QSqlQuery ins(m_db);
        ins.prepare("INSERT INTO users (username, password) VALUES (?, ?)");
        ins.addBindValue("demo");
        ins.addBindValue("demo"); // plain for demo (student level) -- change in production
        ins.exec();
    }

    if (!q.exec("SELECT COUNT(*) FROM tables")) return true;
    q.next();
    if (q.value(0).toInt() == 0) {
        QSqlQuery ins(m_db);
        ins.exec("INSERT INTO tables (id, seats, description) VALUES (1, 2, 'Mesa 1 - ventana')");
        ins.exec("INSERT INTO tables (id, seats, description) VALUES (2, 4, 'Mesa 2 - centro')");
        ins.exec("INSERT INTO tables (id, seats, description) VALUES (3, 4, 'Mesa 3 - esquina')");
        ins.exec("INSERT INTO tables (id, seats, description) VALUES (4, 6, 'Mesa 4 - terraza')");
    }

    return true;
}

bool DatabaseManager::checkLogin(const QString &username, const QString &password)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT password FROM users WHERE username = ?");
    q.addBindValue(username);
    if (!q.exec()) return false;
    if (q.next()) {
        QString pw = q.value(0).toString();
        return pw == password;
    }
    return false;
}

QVariantList DatabaseManager::availableTables(int seats)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT id, seats, description FROM tables WHERE seats >= ? ORDER BY seats ASC");
    q.addBindValue(seats);
    QVariantList list;
    if (q.exec()) {
        while (q.next()) {
            QVariantMap m;
            m["id"] = q.value(0);
            m["seats"] = q.value(1);
            m["description"] = q.value(2);
            list.append(m);
        }
    }
    return list;
}

bool DatabaseManager::addReservation(const QString &name, int tableId, int guests, const QString &datetime)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO reservations (name, table_id, guests, datetime) VALUES (?, ?, ?, ?)");
    q.addBindValue(name);
    q.addBindValue(tableId);
    q.addBindValue(guests);
    q.addBindValue(datetime);
    return q.exec();
}

QVariantList DatabaseManager::reservations()
{
    QSqlQuery q(m_db);
    q.prepare("SELECT r.id, r.name, r.table_id, r.guests, r.datetime, t.description FROM reservations r LEFT JOIN tables t ON r.table_id = t.id ORDER BY r.datetime DESC");
    QVariantList list;
    if (q.exec()) {
        while (q.next()) {
            QVariantMap m;
            m["id"] = q.value(0);
            m["name"] = q.value(1);
            m["table_id"] = q.value(2);
            m["guests"] = q.value(3);
            m["datetime"] = q.value(4);
            m["table_desc"] = q.value(5);
            list.append(m);
        }
    }
    return list;
}