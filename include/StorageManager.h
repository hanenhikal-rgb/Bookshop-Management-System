#ifndef STORAGEMANAGER_H
#define STORAGEMANAGER_H

#include "Inventory.h"
#include "Customer.h"
#include "Sale.h"
#include "User.h"
#include <QVector>
#include <QString>

class StorageManager {
public:
    static void ensureDataFiles();
    static void loadBooks(Inventory& inventory);
    static void saveBooks(const Inventory& inventory);
    static QVector<Customer> loadCustomers();
    static void saveCustomers(const QVector<Customer>& customers);
    static QVector<Sale> loadSales();
    static void appendSale(const Sale& sale);
    static QVector<User*> loadUsers();
};

#endif
