#include "OrderItem.h"

OrderItem::OrderItem(const QString& isbnValue, const QString& titleValue,
                     int quantityValue, double priceValue)
    : isbn(isbnValue), title(titleValue), quantity(quantityValue), unitPrice(priceValue) {}

QString OrderItem::getIsbn() const { return isbn; }
QString OrderItem::getTitle() const { return title; }
int OrderItem::getQuantity() const { return quantity; }
double OrderItem::getUnitPrice() const { return unitPrice; }
double OrderItem::getSubtotal() const { return quantity * unitPrice; }
