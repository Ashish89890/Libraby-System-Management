#ifndef MEMBER_H
#define MEMBER_H

#include "User.h"
#include "Observer.h"
#include <vector>
#include <map>
#include <ctime>

class Member : public User, public Observer {
private:
    std::vector<int> borrowedBooks;

    // 🔥 Add this to store borrow timestamps
    std::map<int, time_t> borrowDates; // bookId -> borrow time

public:
    Member(int id, std::string n);

    void borrowBook(int bookId);
    void returnBook(int bookId);
    void displayMenu() override;
    std::string getType() const override;
    void update(const std::string& message) override;

    std::vector<int>& getBorrowedBooks() { return borrowedBooks; }

    // Optional helpers
    time_t getBorrowDate(int bookId) { return borrowDates[bookId]; }
    void removeBorrowDate(int bookId) { borrowDates.erase(bookId); }
};
#endif
