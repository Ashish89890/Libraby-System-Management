#ifndef PERSISTENCEMANAGER_H
#define PERSISTENCEMANAGER_H

#include "Book.h"
#include "User.h"
#include <vector>
#include <string>

class PersistenceManager {
public:
    static void saveBooks(const std::vector<Book>& books, const std::string& filename);
    static std::vector<Book> loadBooks(const std::string& filename);

    static void saveUsers(const std::vector<User*>& users, const std::string& filename);
    static std::vector<User*> loadUsers(const std::string& filename);
};

#endif
