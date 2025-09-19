#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "User.h"
#include "Observer.h"
#include <vector>

class Library
{
private:
    std::vector<Book> books;
    std::vector<User *> users;
    std::vector<Observer *> observers;

public:
    void addUser(User *user);
    void addBook(const Book &book);
    void removeBook(int bookId);

    Book *findBook(int bookId);
    void showAllBooks() const;

    std::vector<Book> &getBooks();
    std::vector<User *> &getUsers();

    // Observer pattern
    void addObserver(Observer *obs);
    void notify(const std::string &message);
    // Library.h (add this public method)
    std::vector<Book *> getAvailableBooks()
    {
        std::vector<Book *> available;
        for (auto &b : books)
        {
            if (!b.getStatus()) // not issued
                available.push_back(&b);
        }
        return available;
    }
};

#endif
