#include "../include/Library.h"
#include <iostream>
#include <algorithm>   // ✅ Add this
void Library::addUser(User* user) { users.push_back(user); }
void Library::addBook(const Book& book) { books.push_back(book); }
void Library::removeBook(int bookId) {
    books.erase(std::remove_if(books.begin(), books.end(), [bookId](Book& b){ return b.getId() == bookId; }), books.end());
}

Book* Library::findBook(int bookId) {
    for (auto &b : books) if (b.getId() == bookId) return &b;
    return nullptr;
}

void Library::showAllBooks() const {
    for (const auto& b : books) {
        std::cout << b.getId() << " - " << b.getTitle() << " by " << b.getAuthor()
                  << (b.getStatus() ? " [Issued]" : " [Available]") << std::endl;
    }
}

std::vector<Book>& Library::getBooks() { return books; }
std::vector<User*>& Library::getUsers() { return users; }

void Library::addObserver(Observer* obs) { observers.push_back(obs); }
void Library::notify(const std::string& message) {
    for (auto* obs : observers) obs->update(message);
}
