#include "Customer.h"

Customer::Customer() : id(0) {}
Customer::Customer(int idValue, const QString& nameValue, const QString& phoneValue)
    : id(idValue), name(nameValue), phone(phoneValue) {}

int Customer::getId() const { return id; }
QString Customer::getName() const { return name; }
QString Customer::getPhone() const { return phone; }
void Customer::setName(const QString& value) { name = value; }
void Customer::setPhone(const QString& value) { phone = value; }
