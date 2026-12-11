#ifndef BOOKSHOPAPP_H
#define BOOKSHOPAPP_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QVector>
#include "Inventory.h"
#include "Customer.h"
#include "Sale.h"
#include "User.h"

class BookshopApp : public QMainWindow {
    Q_OBJECT

private:
    Inventory inventory;
    QVector<Customer> customers;
    QVector<Sale> sales;
    QVector<User*> users;
    User* currentUser = nullptr;
    int nextCustomerId = 1;
    int nextSaleId = 1;

    QTableWidget* booksTable;
    QTableWidget* customersTable;
    QTableWidget* cartTable;
    QTableWidget* salesTable;
    QLineEdit* bookSearch;
    QComboBox* customerCombo;
    QComboBox* bookCombo;
    QLineEdit* saleQuantity;
    QLabel* totalLabel;
    QLabel* dailyTotalLabel;
    QLabel* bestSellerLabel;

    void createLogin();
    void createMainWindow();
    void refreshBooks();
    void refreshCustomers();
    void refreshSales();
    void addBookDialog();
    void editBookDialog();
    void deleteBook();
    void addCustomerDialog();
    void editCustomerDialog();
    void deleteCustomer();
    void addToCart();
    void checkout();
    void refreshCustomerCombo();
    void showReports();
    void saveAll();
    void applyRolePermissions();

public:
    explicit BookshopApp(QWidget* parent = nullptr);
    ~BookshopApp() override;
};

#endif
