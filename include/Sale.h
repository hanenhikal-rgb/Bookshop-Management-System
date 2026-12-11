#ifndef SALE_H
#define SALE_H

#include "OrderItem.h"
#include <QDateTime>
#include <QVector>

class Sale {
private:
    int id;
    int customerId;
    QString customerName;
    QDateTime date;
    QVector<OrderItem> items;

public:
    Sale(int id, int customerId, const QString& customerName);
    void addItem(const OrderItem& item);
    int getId() const;
    int getCustomerId() const;
    QString getCustomerName() const;
    QDateTime getDate() const;
    const QVector<OrderItem>& getItems() const;
    double getTotal() const;
};

#endif
