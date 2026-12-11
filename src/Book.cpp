#include "Book.h"

Book::Book() : price(0.0), quantity(0) {}

Book::Book(const QString& isbnValue, const QString& titleValue,
           const QString& authorValue, const QString& categoryValue,
           double priceValue, int quantityValue)
    : isbn(isbnValue), title(titleValue), author(authorValue),
      category(categoryValue), price(priceValue), quantity(quantityValue) {}

QString Book::getIsbn() const { return isbn; }
QString Book::getTitle() const { return title; }
QString Book::getAuthor() const { return author; }
QString Book::getCategory() const { return category; }
double Book::getPrice() const { return price; }
int Book::getQuantity() const { return quantity; }

void Book::setTitle(const QString& value) { title = value; }
void Book::setAuthor(const QString& value) { author = value; }
void Book::setCategory(const QString& value) { category = value; }

bool Book::setPrice(double value) {
    if (value < 0) return false;
    price = value;
    return true;
}

bool Book::setQuantity(int value) {
    if (value < 0) return false;
    quantity = value;
    return true;
}
