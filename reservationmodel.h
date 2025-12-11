#ifndef RESERVATIONMODEL_H
#define RESERVATIONMODEL_H

#include <QAbstractListModel>
#include <QVariantList>
class DatabaseManager;

class ReservationModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        TableRole,
        GuestsRole,
        DateTimeRole,
        TableDescRole
    };
    explicit ReservationModel(DatabaseManager *dbm, QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;
    Q_INVOKABLE void refresh();
private:
    QVariantList m_items;
    DatabaseManager *m_dbm;
};

#endif // RESERVATIONMODEL_H