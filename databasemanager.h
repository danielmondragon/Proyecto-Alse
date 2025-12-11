#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QVariantList>

class DatabaseManager : public QObject
{
    Q_OBJECT
public:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();
    Q_INVOKABLE bool openDatabase();
    Q_INVOKABLE bool checkLogin(const QString &username, const QString &password);
    Q_INVOKABLE QVariantList availableTables(int seats);
    Q_INVOKABLE bool addReservation(const QString &name, int tableId, int guests, const QString &datetime);
    Q_INVOKABLE QVariantList reservations();
private:
    QSqlDatabase m_db;
    bool initializeIfNeeded();
};

#endif // DATABASEMANAGER_H