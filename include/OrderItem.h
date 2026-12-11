#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <QString>

class OrderItem {
private:
    QString isbn;
    QString title;
    int quantity;
    double unitPrice;

public:
    OrderItem(const QString& isbn, const QString& title, int quantity, double unitPrice);
    QString getIsbn() const;
    QString getTitle() const;
    int getQuantity() const;
    double getUnitPrice() const;
    double getSubtotal() const;
};

#endif
