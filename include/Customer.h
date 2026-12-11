#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <QString>

class Customer {
private:
    int id;
    QString name;
    QString phone;

public:
    Customer();
    Customer(int id, const QString& name, const QString& phone);

    int getId() const;
    QString getName() const;
    QString getPhone() const;

    void setName(const QString& value);
    void setPhone(const QString& value);
};

#endif
