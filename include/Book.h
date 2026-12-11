#ifndef BOOK_H
#define BOOK_H

#include <QString>

class Book {
private:
    QString isbn;
    QString title;
    QString author;
    QString category;
    double price;
    int quantity;

public:
    Book();
    Book(const QString& isbn, const QString& title, const QString& author,
         const QString& category, double price, int quantity);

    QString getIsbn() const;
    QString getTitle() const;
    QString getAuthor() const;
    QString getCategory() const;
    double getPrice() const;
    int getQuantity() const;

    void setTitle(const QString& value);
    void setAuthor(const QString& value);
    void setCategory(const QString& value);
    bool setPrice(double value);
    bool setQuantity(int value);
};

#endif
