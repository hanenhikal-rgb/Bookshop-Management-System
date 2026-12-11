#include "Sale.h"

Sale::Sale(int idValue, int customerIdValue, const QString& customerNameValue)
    : id(idValue), customerId(customerIdValue), customerName(customerNameValue),
      date(QDateTime::currentDateTime()) {}

void Sale::addItem(const OrderItem& item) { items.append(item); }
int Sale::getId() const { return id; }
int Sale::getCustomerId() const { return customerId; }
QString Sale::getCustomerName() const { return customerName; }
QDateTime Sale::getDate() const { return date; }
const QVector<OrderItem>& Sale::getItems() const { return items; }

double Sale::getTotal() const {
    double total = 0;
    for (const OrderItem& item : items) total += item.getSubtotal();
    return total;
}
