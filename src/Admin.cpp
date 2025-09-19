#include "../include/Admin.h"
#include <iostream>
#include <algorithm>   // ✅ Add this
Admin::Admin(int id, std::string n) : User(id, n) {}

void Admin::addBook(std::vector<Book>& books, const Book& b) {
    books.push_back(b);
    std::cout << "Book added: " << b.getTitle() << std::endl;
}

void Admin::removeBook(std::vector<Book>& books, int bookId) {
    books.erase(std::remove_if(books.begin(), books.end(), [bookId](Book& b){ return b.getId() == bookId; }), books.end());
    std::cout << "Book removed with ID: " << bookId << std::endl;
}

void Admin::displayMenu() {
    std::cout << "Admin Menu for " << name << "\n1. Add Book\n2. Remove Book\n3. View All Books\n";
}

std::string Admin::getType() const { return "Admin"; }
