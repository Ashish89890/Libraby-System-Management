#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"
#include <vector>
#include "Book.h"

class Admin : public User {
public:
    Admin(int id, std::string n);
    void addBook(std::vector<Book>& books, const Book& b);
    void removeBook(std::vector<Book>& books, int bookId);
    void displayMenu() override;
    std::string getType() const override;
};

#endif
