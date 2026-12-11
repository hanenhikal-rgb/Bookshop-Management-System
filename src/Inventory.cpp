#include "Inventory.h"

const QVector<Book>& Inventory::getBooks() const { return books; }

int Inventory::findBookIndex(const QString& isbn) const {
    for (int i = 0; i < books.size(); ++i)
        if (books[i].getIsbn() == isbn) return i;
    return -1;
}

bool Inventory::addBook(const Book& book) {
    if (book.getIsbn().trimmed().isEmpty() || findBookIndex(book.getIsbn()) != -1 ||
        book.getPrice() < 0 || book.getQuantity() < 0) return false;
    books.append(book);
    return true;
}

bool Inventory::updateBook(const QString& isbn, const Book& updatedBook) {
    int index = findBookIndex(isbn);
    if (index == -1 || updatedBook.getPrice() < 0 || updatedBook.getQuantity() < 0)
        return false;
    books[index] = updatedBook;
    return true;
}

bool Inventory::deleteBook(const QString& isbn) {
    int index = findBookIndex(isbn);
    if (index == -1) return false;
    books.removeAt(index);
    return true;
}

bool Inventory::reduceStock(const QString& isbn, int amount) {
    int index = findBookIndex(isbn);
    if (index == -1 || amount <= 0 || books[index].getQuantity() < amount) return false;
    return books[index].setQuantity(books[index].getQuantity() - amount);
}

bool Inventory::increaseStock(const QString& isbn, int amount) {
    int index = findBookIndex(isbn);
    if (index == -1 || amount <= 0) return false;
    return books[index].setQuantity(books[index].getQuantity() + amount);
}
