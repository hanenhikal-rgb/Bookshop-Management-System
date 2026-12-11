#include "StorageManager.h"
#include <QDir>
#include <QFile>
#include <QTextStream>

static QString dataPath(const QString& name) {
    QDir().mkpath("data");
    return "data/" + name;
}

void StorageManager::ensureDataFiles() {
    const QStringList names = {"books.txt", "customers.txt", "sales.txt", "users.txt"};
    for (const QString& name : names) {
        QFile file(dataPath(name));
        if (!file.exists()) file.open(QIODevice::WriteOnly | QIODevice::Text);
    }

    QFile users(dataPath("users.txt"));
    if (users.open(QIODevice::ReadOnly | QIODevice::Text)) {
        bool empty = users.size() == 0;
        users.close();
        if (empty && users.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&users);
            out << "admin|admin123|Admin\n";
            out << "cashier|cashier123|Cashier\n";
        }
    }
}

void StorageManager::loadBooks(Inventory& inventory) {
    QFile file(dataPath("books.txt"));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList p = line.split('|');
        if (p.size() != 6) continue;
        bool priceOk = false, quantityOk = false;
        double price = p[4].toDouble(&priceOk);
        int quantity = p[5].toInt(&quantityOk);
        if (priceOk && quantityOk)
            inventory.addBook(Book(p[0], p[1], p[2], p[3], price, quantity));
    }
}

void StorageManager::saveBooks(const Inventory& inventory) {
    QFile file(dataPath("books.txt"));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const Book& b : inventory.getBooks())
        out << b.getIsbn() << '|' << b.getTitle() << '|' << b.getAuthor() << '|'
            << b.getCategory() << '|' << b.getPrice() << '|' << b.getQuantity() << '\n';
}

QVector<Customer> StorageManager::loadCustomers() {
    QVector<Customer> customers;
    QFile file(dataPath("customers.txt"));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return customers;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QStringList p = in.readLine().split('|');
        if (p.size() == 3) {
            bool ok = false; int id = p[0].toInt(&ok);
            if (ok) customers.append(Customer(id, p[1], p[2]));
        }
    }
    return customers;
}

void StorageManager::saveCustomers(const QVector<Customer>& customers) {
    QFile file(dataPath("customers.txt"));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const Customer& c : customers)
        out << c.getId() << '|' << c.getName() << '|' << c.getPhone() << '\n';
}

QVector<Sale> StorageManager::loadSales() {
    // Sales are stored as a readable transaction log. The report reads this file directly.
    QVector<Sale> sales;
    return sales;
}

void StorageManager::appendSale(const Sale& sale) {
    QFile file(dataPath("sales.txt"));
    if (!file.open(QIODevice::Append | QIODevice::Text)) return;
    QTextStream out(&file);
    out << sale.getId() << '|' << sale.getDate().toString(Qt::ISODate) << '|'
        << sale.getCustomerId() << '|' << sale.getCustomerName() << '|'
        << sale.getTotal() << '|';
    for (const OrderItem& item : sale.getItems())
        out << item.getIsbn() << ':' << item.getQuantity() << ':' << item.getUnitPrice() << ',';
    out << '\n';
}

QVector<User*> StorageManager::loadUsers() {
    QVector<User*> users;
    QFile file(dataPath("users.txt"));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return users;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QStringList p = in.readLine().split('|');
        if (p.size() != 3) continue;
        if (p[2] == "Admin") users.append(new Admin(p[0], p[1]));
        else if (p[2] == "Cashier") users.append(new Cashier(p[0], p[1]));
    }
    return users;
}
