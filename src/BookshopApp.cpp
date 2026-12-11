#include "BookshopApp.h"
#include "StorageManager.h"
#include "OrderItem.h"

#include <QApplication>
#include <QTabWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDate>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#include <QGroupBox>
#include <QTimer>
#include <QMap>
#include <QBrush>
#include <QtAlgorithms>

static QTableWidget* makeTable(const QStringList& headers) {
    auto* table = new QTableWidget(0, headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    return table;
}

BookshopApp::BookshopApp(QWidget* parent) : QMainWindow(parent) {
    StorageManager::ensureDataFiles();
    StorageManager::loadBooks(inventory);
    customers = StorageManager::loadCustomers();
    users = StorageManager::loadUsers();

    for (const Customer& c : customers)
        nextCustomerId = qMax(nextCustomerId, c.getId() + 1);

    // Continue sale numbering from the last saved sale.
    QFile salesFile("data/sales.txt");

    if (salesFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream salesIn(&salesFile);

        while (!salesIn.atEnd()) {
            const QStringList parts = salesIn.readLine().split('|');

            if (!parts.isEmpty()) {
                bool ok = false;
                const int savedId = parts[0].toInt(&ok);

                if (ok)
                    nextSaleId = qMax(nextSaleId, savedId + 1);
            }
        }
    }

    createLogin();
}

BookshopApp::~BookshopApp() {
    saveAll();
    qDeleteAll(users);
}

void BookshopApp::createLogin() {
    auto* dialog = new QDialog(this);
    dialog->setWindowTitle("Bookshop - Login");
    dialog->setFixedSize(360, 220);

    auto* layout = new QVBoxLayout(dialog);

    auto* heading = new QLabel("BOOKSHOP MANAGEMENT SYSTEM");
    heading->setAlignment(Qt::AlignCenter);
    heading->setStyleSheet("font-size:18px;font-weight:bold;color:#24476b;");

    auto* username = new QLineEdit;
    username->setPlaceholderText("Username");

    auto* password = new QLineEdit;
    password->setPlaceholderText("Password");
    password->setEchoMode(QLineEdit::Password);

    auto* loginButton = new QPushButton("Login");

    layout->addWidget(heading);
    layout->addWidget(username);
    layout->addWidget(password);
    layout->addWidget(loginButton);

    connect(loginButton, &QPushButton::clicked, dialog, [=]() {
        for (User* user : users) {
            if (user->getUsername() == username->text() &&
                user->checkPassword(password->text())) {

                currentUser = user;
                dialog->accept();
                createMainWindow();
                return;
            }
        }

        QMessageBox::warning(
            dialog,
            "Login failed",
            "Incorrect username or password."
        );
    });

    if (dialog->exec() != QDialog::Accepted) {
        if (!currentUser)
            QTimer::singleShot(0, qApp, &QApplication::quit);
    }

    dialog->deleteLater();
}

void BookshopApp::createMainWindow() {
    setWindowTitle("Bookshop Management System - " + currentUser->getRole());
    resize(1100, 720);

    auto* tabs = new QTabWidget;
    setCentralWidget(tabs);

    // Inventory tab
    auto* inventoryPage = new QWidget;
    auto* inventoryLayout = new QVBoxLayout(inventoryPage);
    auto* searchRow = new QHBoxLayout;

    bookSearch = new QLineEdit;
    bookSearch->setPlaceholderText(
        "Search by title, author, ISBN or category"
    );

    auto* searchButton = new QPushButton("Search");
    auto* addButton = new QPushButton("Add Book");
    auto* editButton = new QPushButton("Edit Book");
    auto* deleteButton = new QPushButton("Delete Book");

    searchRow->addWidget(bookSearch);
    searchRow->addWidget(searchButton);
    searchRow->addWidget(addButton);
    searchRow->addWidget(editButton);
    searchRow->addWidget(deleteButton);

    booksTable = makeTable({
        "ISBN", "Title", "Author", "Category", "Price", "Quantity"
    });

    inventoryLayout->addLayout(searchRow);
    inventoryLayout->addWidget(booksTable);

    tabs->addTab(inventoryPage, "Inventory");

    connect(searchButton, &QPushButton::clicked,
            this, &BookshopApp::refreshBooks);

    connect(bookSearch, &QLineEdit::returnPressed,
            this, &BookshopApp::refreshBooks);

    connect(addButton, &QPushButton::clicked,
            this, &BookshopApp::addBookDialog);

    connect(editButton, &QPushButton::clicked,
            this, &BookshopApp::editBookDialog);

    connect(deleteButton, &QPushButton::clicked,
            this, &BookshopApp::deleteBook);

    // Customers tab
    auto* customersPage = new QWidget;
    auto* customersLayout = new QVBoxLayout(customersPage);
    auto* customerButtons = new QHBoxLayout;

    auto* addCustomer = new QPushButton("Add Customer");
    auto* editCustomer = new QPushButton("Edit Customer");
    auto* deleteCustomerButton = new QPushButton("Delete Customer");

    customerButtons->addWidget(addCustomer);
    customerButtons->addWidget(editCustomer);
    customerButtons->addWidget(deleteCustomerButton);

    customersTable = makeTable({"ID", "Name", "Phone"});

    customersLayout->addLayout(customerButtons);
    customersLayout->addWidget(customersTable);

    tabs->addTab(customersPage, "Customers");

    connect(addCustomer, &QPushButton::clicked,
            this, &BookshopApp::addCustomerDialog);

    connect(editCustomer, &QPushButton::clicked,
            this, &BookshopApp::editCustomerDialog);

    connect(deleteCustomerButton, &QPushButton::clicked,
            this, &BookshopApp::deleteCustomer);

    // Sales tab
    auto* salesPage = new QWidget;
    auto* salesLayout = new QVBoxLayout(salesPage);
    auto* saleForm = new QHBoxLayout;

    customerCombo = new QComboBox;
    bookCombo = new QComboBox;

    saleQuantity = new QLineEdit("1");
    saleQuantity->setMaximumWidth(70);

    auto* addToCartButton = new QPushButton("Add to Cart");

    saleForm->addWidget(new QLabel("Customer:"));
    saleForm->addWidget(customerCombo);
    saleForm->addWidget(new QLabel("Book:"));
    saleForm->addWidget(bookCombo);
    saleForm->addWidget(new QLabel("Qty:"));
    saleForm->addWidget(saleQuantity);
    saleForm->addWidget(addToCartButton);

    cartTable = makeTable({
        "ISBN", "Book", "Quantity", "Unit Price", "Subtotal"
    });

    auto* checkoutRow = new QHBoxLayout;

    totalLabel = new QLabel("Total: 0.00");

    auto* checkoutButton = new QPushButton("Checkout");

    checkoutRow->addWidget(totalLabel);
    checkoutRow->addStretch();
    checkoutRow->addWidget(checkoutButton);

    salesLayout->addLayout(saleForm);
    salesLayout->addWidget(cartTable);
    salesLayout->addLayout(checkoutRow);

    tabs->addTab(salesPage, "Sales");

    refreshCustomerCombo();

    connect(addToCartButton, &QPushButton::clicked,
            this, &BookshopApp::addToCart);

    connect(checkoutButton, &QPushButton::clicked,
            this, &BookshopApp::checkout);

    // Reports tab
    auto* reportsPage = new QWidget;
    auto* reportsLayout = new QVBoxLayout(reportsPage);

    dailyTotalLabel = new QLabel("Today's Sales Total: 0.00");
    bestSellerLabel = new QLabel("Best-Selling Book: No sales yet");

    dailyTotalLabel->setStyleSheet(
        "font-size: 16px; font-weight: bold; padding: 8px;"
    );

    bestSellerLabel->setStyleSheet(
        "font-size: 16px; font-weight: bold; padding: 8px;"
    );

    auto* reportButton = new QPushButton("Refresh Reports");

    salesTable = makeTable({
        "Sale ID", "Date", "Customer", "Total"
    });

    reportsLayout->addWidget(dailyTotalLabel);
    reportsLayout->addWidget(bestSellerLabel);
    reportsLayout->addWidget(reportButton);
    reportsLayout->addWidget(salesTable);

    tabs->addTab(reportsPage, "Reports");

    connect(reportButton, &QPushButton::clicked,
            this, &BookshopApp::showReports);

    applyRolePermissions();
    refreshBooks();
    refreshCustomers();
    refreshSales();
    refreshCustomerCombo();
    show();
}

void BookshopApp::applyRolePermissions() {
    bool admin = currentUser && currentUser->canManageInventory();

    for (QPushButton* button : findChildren<QPushButton*>()) {
        if (button->text() == "Add Book" ||
            button->text() == "Edit Book" ||
            button->text() == "Delete Book") {
            button->setEnabled(admin);
        }
    }

    for (QTabWidget* tabWidget : findChildren<QTabWidget*>()) {
        int reportsIndex = -1;

        for (int i = 0; i < tabWidget->count(); ++i) {
            if (tabWidget->tabText(i) == "Reports") {
                reportsIndex = i;
                break;
            }
        }

        if (currentUser && !currentUser->canViewReports() &&
            reportsIndex >= 0) {
            tabWidget->setTabEnabled(reportsIndex, false);
        }
    }
}

void BookshopApp::refreshBooks() {
    if (!booksTable) return;

    booksTable->setRowCount(0);

    QString query = bookSearch
        ? bookSearch->text().trimmed().toLower()
        : "";

    for (const Book& b : inventory.getBooks()) {
        QString combined = (
            b.getIsbn() + " " +
            b.getTitle() + " " +
            b.getAuthor() + " " +
            b.getCategory()
        ).toLower();

        if (!query.isEmpty() && !combined.contains(query))
            continue;

        int row = booksTable->rowCount();
        booksTable->insertRow(row);

        QStringList values = {
            b.getIsbn(),
            b.getTitle(),
            b.getAuthor(),
            b.getCategory(),
            QString::number(b.getPrice(), 'f', 2),
            QString::number(b.getQuantity())
        };

        for (int col = 0; col < values.size(); ++col) {
            booksTable->setItem(
                row, col,
                new QTableWidgetItem(values[col])
            );
        }

        if (b.getQuantity() <= 3) {
            for (int col = 0; col < 6; ++col)
                booksTable->item(row, col)->setForeground(QBrush(Qt::red));
        }
    }

    bookCombo->clear();

    for (const Book& b : inventory.getBooks()) {
        if (b.getQuantity() > 0)
            bookCombo->addItem(
                b.getTitle() + " (" + b.getIsbn() + ")",
                b.getIsbn()
            );
    }
}

void BookshopApp::refreshCustomers() {
    customersTable->setRowCount(0);

    for (const Customer& c : customers) {
        int row = customersTable->rowCount();
        customersTable->insertRow(row);

        customersTable->setItem(
            row, 0,
            new QTableWidgetItem(QString::number(c.getId()))
        );

        customersTable->setItem(
            row, 1,
            new QTableWidgetItem(c.getName())
        );

        customersTable->setItem(
            row, 2,
            new QTableWidgetItem(c.getPhone())
        );
    }

    refreshCustomerCombo();
}

void BookshopApp::refreshCustomerCombo() {
    if (!customerCombo) return;

    customerCombo->clear();

    for (const Customer& c : customers) {
        customerCombo->addItem(
            c.getName() + " (#" + QString::number(c.getId()) + ")",
            c.getId()
        );
    }
}

void BookshopApp::refreshSales() {
    if (!salesTable) return;

    salesTable->setRowCount(0);

    QFile file("data/sales.txt");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);

    while (!in.atEnd()) {
        QStringList p = in.readLine().split('|');

        if (p.size() < 5)
            continue;

        int row = salesTable->rowCount();
        salesTable->insertRow(row);

        salesTable->setItem(row, 0, new QTableWidgetItem(p[0]));
        salesTable->setItem(row, 1, new QTableWidgetItem(p[1]));
        salesTable->setItem(row, 2, new QTableWidgetItem(p[3]));
        salesTable->setItem(row, 3, new QTableWidgetItem(p[4]));
    }
}

void BookshopApp::addBookDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Add Book");

    QFormLayout form(&dialog);

    QLineEdit isbn, title, author, category, price, quantity;

    form.addRow("ISBN:", &isbn);
    form.addRow("Title:", &title);
    form.addRow("Author:", &author);
    form.addRow("Category:", &category);
    form.addRow("Price:", &price);
    form.addRow("Quantity:", &quantity);

    QDialogButtonBox buttons(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel
    );

    form.addRow(&buttons);

    connect(&buttons, &QDialogButtonBox::accepted,
            &dialog, &QDialog::accept);

    connect(&buttons, &QDialogButtonBox::rejected,
            &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    bool pOk = false, qOk = false;

    double p = price.text().toDouble(&pOk);
    int q = quantity.text().toInt(&qOk);

    if (!pOk || !qOk ||
        isbn.text().trimmed().isEmpty() ||
        title.text().trimmed().isEmpty() ||
        author.text().trimmed().isEmpty() ||
        category.text().trimmed().isEmpty() ||
        p < 0 || q < 0) {

        QMessageBox::warning(
            this,
            "Invalid data",
            "Enter complete data, a valid price and a non-negative quantity."
        );

        return;
    }

    if (!inventory.addBook(
        Book(isbn.text(), title.text(), author.text(),
             category.text(), p, q)
    )) {
        QMessageBox::warning(
            this,
            "Add failed",
            "This ISBN already exists or the data is invalid."
        );

        return;
    }

    saveAll();
    refreshBooks();
}

void BookshopApp::editBookDialog() {
    int row = booksTable->currentRow();

    if (row < 0) {
        QMessageBox::information(
            this, "Select book", "Select a book first."
        );
        return;
    }

    QString isbnValue = booksTable->item(row, 0)->text();
    int index = inventory.findBookIndex(isbnValue);

    if (index < 0) return;

    const Book old = inventory.getBooks()[index];

    QDialog dialog(this);
    dialog.setWindowTitle("Edit Book");

    QFormLayout form(&dialog);

    QLineEdit title(old.getTitle());
    QLineEdit author(old.getAuthor());
    QLineEdit category(old.getCategory());
    QLineEdit price(QString::number(old.getPrice()));
    QLineEdit quantity(QString::number(old.getQuantity()));

    form.addRow("Title:", &title);
    form.addRow("Author:", &author);
    form.addRow("Category:", &category);
    form.addRow("Price:", &price);
    form.addRow("Quantity:", &quantity);

    QDialogButtonBox buttons(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel
    );

    form.addRow(&buttons);

    connect(&buttons, &QDialogButtonBox::accepted,
            &dialog, &QDialog::accept);

    connect(&buttons, &QDialogButtonBox::rejected,
            &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    bool pOk = false, qOk = false;

    double p = price.text().toDouble(&pOk);
    int q = quantity.text().toInt(&qOk);

    if (!pOk || !qOk || p < 0 || q < 0) {
        QMessageBox::warning(
            this,
            "Invalid data",
            "Price and quantity must be valid non-negative numbers."
        );

        return;
    }

    Book updated(
        isbnValue,
        title.text(),
        author.text(),
        category.text(),
        p,
        q
    );

    inventory.updateBook(isbnValue, updated);

    saveAll();
    refreshBooks();
}

void BookshopApp::deleteBook() {
    int row = booksTable->currentRow();

    if (row < 0) {
        QMessageBox::information(
            this, "Select book", "Select a book first."
        );
        return;
    }

    QString isbn = booksTable->item(row, 0)->text();

    if (QMessageBox::question(
        this, "Confirm", "Delete selected book?"
    ) != QMessageBox::Yes)
        return;

    inventory.deleteBook(isbn);

    saveAll();
    refreshBooks();
}

void BookshopApp::addCustomerDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Add Customer");

    QFormLayout form(&dialog);

    QLineEdit name, phone;

    form.addRow("Name:", &name);
    form.addRow("Phone:", &phone);

    QDialogButtonBox buttons(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel
    );

    form.addRow(&buttons);

    connect(&buttons, &QDialogButtonBox::accepted,
            &dialog, &QDialog::accept);

    connect(&buttons, &QDialogButtonBox::rejected,
            &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    if (name.text().trimmed().isEmpty() ||
        phone.text().trimmed().isEmpty()) {

        QMessageBox::warning(
            this, "Invalid data", "Name and phone are required."
        );

        return;
    }

    customers.append(
        Customer(nextCustomerId++, name.text(), phone.text())
    );

    saveAll();
    refreshCustomers();
}

void BookshopApp::editCustomerDialog() {
    int row = customersTable->currentRow();

    if (row < 0) {
        QMessageBox::information(
            this, "Select customer", "Select a customer first."
        );
        return;
    }

    int id = customersTable->item(row, 0)->text().toInt();

    for (Customer& c : customers) {
        if (c.getId() != id)
            continue;

        bool ok = false;

        QString name = QInputDialog::getText(
            this,
            "Edit Customer",
            "Name:",
            QLineEdit::Normal,
            c.getName(),
            &ok
        );

        if (!ok) return;

        QString phone = QInputDialog::getText(
            this,
            "Edit Customer",
            "Phone:",
            QLineEdit::Normal,
            c.getPhone(),
            &ok
        );

        if (!ok) return;

        if (name.trimmed().isEmpty() ||
            phone.trimmed().isEmpty()) {

            QMessageBox::warning(
                this, "Invalid data", "Name and phone are required."
            );

            return;
        }

        c.setName(name);
        c.setPhone(phone);
        break;
    }

    saveAll();
    refreshCustomers();
}

void BookshopApp::deleteCustomer() {
    int row = customersTable->currentRow();

    if (row < 0) {
        QMessageBox::information(
            this, "Select customer", "Select a customer first."
        );
        return;
    }

    int id = customersTable->item(row, 0)->text().toInt();

    if (QMessageBox::question(
        this, "Confirm", "Delete selected customer?"
    ) != QMessageBox::Yes)
        return;

    for (int i = 0; i < customers.size(); ++i) {
        if (customers[i].getId() == id) {
            customers.removeAt(i);
            break;
        }
    }

    saveAll();
    refreshCustomers();
}

void BookshopApp::addToCart() {
    if (customerCombo->count() == 0) {
        QMessageBox::warning(
            this, "No customers",
            "Add a customer before making a sale."
        );
        return;
    }

    if (bookCombo->count() == 0) {
        QMessageBox::warning(
            this, "No stock", "There are no books in stock."
        );
        return;
    }

    bool ok = false;
    int qty = saleQuantity->text().toInt(&ok);

    if (!ok || qty <= 0) {
        QMessageBox::warning(
            this, "Invalid quantity",
            "Quantity must be greater than zero."
        );
        return;
    }

    QString isbn = bookCombo->currentData().toString();
    int index = inventory.findBookIndex(isbn);

    if (index < 0 ||
        inventory.getBooks()[index].getQuantity() < qty) {

        QMessageBox::warning(
            this, "Insufficient stock",
            "Not enough copies in stock."
        );

        return;
    }

    const Book& b = inventory.getBooks()[index];

    int existingRow = -1;

    for (int r = 0; r < cartTable->rowCount(); ++r) {
        if (cartTable->item(r, 0)->text() == isbn) {
            existingRow = r;
            break;
        }
    }

    if (existingRow >= 0) {
        int oldQty = cartTable->item(existingRow, 2)->text().toInt();

        if (oldQty + qty > b.getQuantity()) {
            QMessageBox::warning(
                this, "Insufficient stock",
                "The cart quantity is greater than the available stock."
            );
            return;
        }

        int newQty = oldQty + qty;

        cartTable->item(existingRow, 2)->setText(
            QString::number(newQty)
        );

        cartTable->item(existingRow, 4)->setText(
            QString::number(newQty * b.getPrice(), 'f', 2)
        );

    } else {
        int row = cartTable->rowCount();
        cartTable->insertRow(row);

        QStringList values = {
            b.getIsbn(),
            b.getTitle(),
            QString::number(qty),
            QString::number(b.getPrice(), 'f', 2),
            QString::number(qty * b.getPrice(), 'f', 2)
        };

        for (int col = 0; col < values.size(); ++col) {
            cartTable->setItem(
                row, col,
                new QTableWidgetItem(values[col])
            );
        }
    }

    double total = 0;

    for (int r = 0; r < cartTable->rowCount(); ++r)
        total += cartTable->item(r, 4)->text().toDouble();

    totalLabel->setText(
        "Total: " + QString::number(total, 'f', 2)
    );
}

void BookshopApp::checkout() {
    if (cartTable->rowCount() == 0 ||
        customerCombo->count() == 0) {

        QMessageBox::warning(
            this, "Empty sale",
            "Choose a customer and add at least one book."
        );

        return;
    }

    for (int row = 0; row < cartTable->rowCount(); ++row) {
        QString isbn = cartTable->item(row, 0)->text();
        int qty = cartTable->item(row, 2)->text().toInt();

        int index = inventory.findBookIndex(isbn);

        if (index < 0 ||
            inventory.getBooks()[index].getQuantity() < qty) {

            QMessageBox::warning(
                this, "Stock changed",
                "There is not enough stock to complete this sale."
            );

            return;
        }
    }

    int customerId = customerCombo->currentData().toInt();
    QString customerName = customerCombo->currentText();

    int marker = customerName.lastIndexOf(" (#");

    if (marker >= 0)
        customerName = customerName.left(marker);

    Sale sale(nextSaleId++, customerId, customerName);

    QString receipt =
        "BOOKSHOP RECEIPT\n"
        "-------------------------\n";

    receipt += "Sale ID: " + QString::number(sale.getId()) + "\n";
    receipt += "Customer: " + customerName + "\n";
    receipt += "Date: " + sale.getDate().toString(Qt::ISODate) + "\n\n";

    for (int row = 0; row < cartTable->rowCount(); ++row) {
        QString isbn = cartTable->item(row, 0)->text();
        int qty = cartTable->item(row, 2)->text().toInt();

        int index = inventory.findBookIndex(isbn);
        const Book b = inventory.getBooks()[index];

        sale.addItem(
            OrderItem(isbn, b.getTitle(), qty, b.getPrice())
        );

        inventory.reduceStock(isbn, qty);

        receipt += b.getTitle() + " x " +
                   QString::number(qty) + " = " +
                   QString::number(qty * b.getPrice(), 'f', 2) +
                   "\n";
    }

    receipt += "\nTOTAL: " +
               QString::number(sale.getTotal(), 'f', 2) +
               "\nThank you!\n";

    StorageManager::appendSale(sale);

    QFile receiptFile(
        "receipts/receipt_" + QString::number(sale.getId()) + ".txt"
    );

    if (receiptFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&receiptFile);
        out << receipt;
    }

    saveAll();

    QMessageBox::information(this, "Sale completed", receipt);

    cartTable->setRowCount(0);
    totalLabel->setText("Total: 0.00");

    refreshBooks();
    refreshSales();
    showReports();
}

void BookshopApp::showReports() {
    refreshSales();

    QFile file("data/sales.txt");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);

    double dailyTotal = 0;
    QMap<QString, int> sold;

    while (!in.atEnd()) {
        QStringList p = in.readLine().split('|');

        if (p.size() < 6)
            continue;

        QDateTime date = QDateTime::fromString(p[1], Qt::ISODate);

        if (date.date() == QDate::currentDate())
            dailyTotal += p[4].toDouble();

        for (const QString& entry :
             p[5].split(',', Qt::SkipEmptyParts)) {

            QStringList parts = entry.split(':');

            if (parts.size() == 3)
                sold[parts[0]] += parts[1].toInt();
        }
    }

    file.close();

    int bestQty = 0;

    for (auto it = sold.begin(); it != sold.end(); ++it)
        bestQty = qMax(bestQty, it.value());

    QStringList bestBooks;

    if (bestQty > 0) {
        for (auto it = sold.begin(); it != sold.end(); ++it) {
            if (it.value() != bestQty)
                continue;

            QString bookTitle = "Deleted book";

            for (const Book& book : inventory.getBooks()) {
                if (book.getIsbn() == it.key()) {
                    bookTitle = book.getTitle();
                    break;
                }
            }

            bestBooks.append(
                bookTitle + " (" + it.key() + ")"
            );
        }
    }

    QString bestBook = "No sales yet";

    if (!bestBooks.isEmpty()) {
        bestBook = bestBooks.join(", ") + " - " +
                   QString::number(bestQty) + " copies sold";
    }

    dailyTotalLabel->setText(
        "Today's Sales Total: " +
        QString::number(dailyTotal, 'f', 2)
    );

    bestSellerLabel->setText(
        "Best-Selling Book: " + bestBook
    );
}

void BookshopApp::saveAll() {
    StorageManager::saveBooks(inventory);
    StorageManager::saveCustomers(customers);
}