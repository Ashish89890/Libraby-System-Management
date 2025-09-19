#include "../include/Book.h"
#include <sstream>

Book::Book(int id, std::string t, std::string a) : bookId(id), title(t), author(a), isIssued(false) {}
Book::Book() : bookId(0), title(""), author(""), isIssued(false) {}

void Book::issueBook() { isIssued = true; }
void Book::returnBook() { isIssued = false; }
bool Book::getStatus() const { return isIssued; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
int Book::getId() const { return bookId; }

std::string Book::serialize() const {
    return std::to_string(bookId) + "," + title + "," + author + "," + (isIssued ? "1" : "0");
}

Book Book::deserialize(const std::string& line) {
    std::stringstream ss(line);
    std::string id, t, a, status;
    getline(ss, id, ',');
    getline(ss, t, ',');
    getline(ss, a, ',');
    getline(ss, status, ',');
    Book b(std::stoi(id), t, a);
    if (status == "1") b.issueBook();
    return b;
}
