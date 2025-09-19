#include "../include/Member.h"
#include <iostream>
#include <algorithm>   
#include <ctime> 
Member::Member(int id, std::string n) : User(id, n) {}

void Member::borrowBook(int bookId) {
    borrowedBooks.push_back(bookId);
    
    // store current time
    std::time_t now = std::time(nullptr);
    borrowDates[bookId] = now;

    // show borrow time and return date (30 days later)
    std::cout << "Borrowed at: " << std::ctime(&now);
    std::time_t returnTime = now + 30*24*60*60; // 30 days in seconds
    std::cout << "Return by: " << std::ctime(&returnTime);
}

void Member::returnBook(int bookId) {
    borrowedBooks.erase(
        std::remove(borrowedBooks.begin(), borrowedBooks.end(), bookId),
        borrowedBooks.end()
    );

    // show borrow time and return date
    if (borrowDates.count(bookId)) {
        std::time_t borrowTime = borrowDates[bookId];
        std::time_t returnTime = borrowTime + 30*24*60*60;
        std::cout << "Borrowed at: " << std::ctime(&borrowTime);
        std::cout << "Returned by: " << std::ctime(&returnTime);
        borrowDates.erase(bookId);
    }
}

void Member::displayMenu() {
    std::cout << "Member Menu for " << name << "\n1. Search Book\n2. Borrow Book\n3. Return Book\n";
}

std::string Member::getType() const { return "Member"; }

void Member::update(const std::string& message) {
    std::cout << "Notification for " << name << ": " << message << std::endl;
}
