#ifndef BOOK_H
#define BOOK_H

#include <string>

class Book {
private:
    int bookId;
    std::string title;
    std::string author;
    bool isIssued;

public:
    Book(int id, std::string t, std::string a);
    Book(); // default constructor for loading from file

    void issueBook();
    void returnBook();

    bool getStatus() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    int getId() const;

    std::string serialize() const;  // For persistence
    static Book deserialize(const std::string& line);
};

#endif
