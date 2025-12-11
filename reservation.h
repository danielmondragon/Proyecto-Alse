#ifndef RESERVATION_H
#define RESERVATION_H

#include <QString>

struct Reservation {
    int id;
    QString name;
    int tableId;
    int guests;
    QString datetime;
};

#endif // RESERVATION_H