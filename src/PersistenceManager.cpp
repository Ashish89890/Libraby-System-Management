#include "../include/PersistenceManager.h"
#include "../include/UserFactory.h"
#include <fstream>
#include <sstream>
#include <iostream>

void PersistenceManager::saveBooks(const std::vector<Book>& books, const std::string& filename) {
    std::ofstream file(filename);
    for (auto &b : books) file << b.serialize() << "\n";
}

std::vector<Book> PersistenceManager::loadBooks(const std::string& filename) {
    std::vector<Book> books;
    std::ifstream file(filename);
    std::string line;
    while (getline(file, line)) {
        books.push_back(Book::deserialize(line));
    }
    return books;
}

void PersistenceManager::saveUsers(const std::vector<User*>& users, const std::string& filename) {
    std::ofstream file(filename);
    for (auto* u : users) file << u->serialize() << "\n";
}

std::vector<User*> PersistenceManager::loadUsers(const std::string& filename) {
    std::vector<User*> users;
    std::ifstream file(filename);
    std::string line;
    while (getline(file, line)) {
        std::stringstream ss(line);
        std::string id, name, type;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, type, ',');
        users.push_back(UserFactory::createUser(type, std::stoi(id), name));
    }
    return users;
}
