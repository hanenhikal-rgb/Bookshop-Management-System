#ifndef INVENTORY_H
#define INVENTORY_H

#include "Book.h"
#include <QVector>

class Inventory {
private:
    QVector<Book> books;

public:
    const QVector<Book>& getBooks() const;
    int findBookIndex(const QString& isbn) const;
    bool addBook(const Book& book);
    bool updateBook(const QString& isbn, const Book& updatedBook);
    bool deleteBook(const QString& isbn);
    bool reduceStock(const QString& isbn, int amount);
    bool increaseStock(const QString& isbn, int amount);
};

#endif
