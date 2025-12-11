#include "reservationmodel.h"
#include "databasemanager.h"

ReservationModel::ReservationModel(DatabaseManager *dbm, QObject *parent)
    : QAbstractListModel(parent), m_dbm(dbm)
{
    refresh();
}

int ReservationModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_items.count();
}

QVariant ReservationModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid()) return {};
    int row = index.row();
    if (row < 0 || row >= m_items.size()) return {};
    QVariantMap m = m_items.at(row).toMap();
    switch (role) {
    case IdRole: return m["id"];
    case NameRole: return m["name"];
    case TableRole: return m["table_id"];
    case GuestsRole: return m["guests"];
    case DateTimeRole: return m["datetime"];
    case TableDescRole: return m["table_desc"];
    default: return {};
    }
}

QHash<int, QByteArray> ReservationModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "resId";
    roles[NameRole] = "resName";
    roles[TableRole] = "resTableId";
    roles[GuestsRole] = "resGuests";
    roles[DateTimeRole] = "resDatetime";
    roles[TableDescRole] = "resTableDesc";
    return roles;
}

void ReservationModel::refresh()
{
    beginResetModel();
    if (m_dbm) m_items = m_dbm->reservations();
    else m_items = {};
    endResetModel();
}