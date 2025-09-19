#include <iostream>
#include "Library.h"
#include "PersistenceManager.h"
#include "UserFactory.h"

int main()
{
    Library lib;

    // Load persisted data
    auto loadedBooks = PersistenceManager::loadBooks("data/books.csv");
    for (auto &b : loadedBooks)
        lib.addBook(b);

    auto loadedUsers = PersistenceManager::loadUsers("data/users.csv");
    for (auto &u : loadedUsers)
        lib.addUser(u);

    // Create one member (Alice) for testing
    User *m1 = UserFactory::createUser("Member", 101, "Alice");
    lib.addUser(m1);
    lib.addObserver(dynamic_cast<Member *>(m1));

    // Hardcoded Admin credentials
    const int adminId = 999;
    const std::string adminPassword = "admin123";

    int choice;
    while (true)
    {
        std::cout << "\n===== Library Menu =====\n";
        std::cout << "1. Show all books\n";
        std::cout << "2. Add new book (Admin)\n";
        std::cout << "3. Borrow book (Member)\n";
        std::cout << "4. Return book (Member)\n";
        std::cout << "5. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        if (choice == 1)
        {
            lib.showAllBooks();
        }
        else if (choice == 2)
        {
            int id;
            std::string title, author;

            int enteredId;
            std::string enteredPass;
            std::cout << "Enter Admin ID: ";
            std::cin >> enteredId;
            std::cout << "Enter Admin Password: ";
            std::cin >> enteredPass;

            if (enteredId == adminId && enteredPass == adminPassword)
            {
                std::cout << "Admin verified!\n";
                std::cout << "Enter book id: ";
                std::cin >> id;
                std::cin.ignore();
                std::cout << "Enter title: ";
                getline(std::cin, title);
                std::cout << "Enter author: ";
                getline(std::cin, author);

                Book newBook(id, title, author);
                lib.addBook(newBook);
                lib.notify("New Book Added: " + title);

                // 🔥 Immediately persist to CSV
                PersistenceManager::saveBooks(lib.getBooks(), "data/books.csv");
            }
            else
            {
                std::cout << "Invalid Admin credentials! Access denied.\n";
            }
        }
        else if (choice == 3)
        {
            Member *memberAlice = dynamic_cast<Member *>(m1);
            if (!memberAlice)
                continue;

            // Show available books
            std::cout << "\nAvailable Books:\n";
            auto availableBooks = lib.getAvailableBooks();
            if (availableBooks.empty())
            {
                std::cout << "No books available for borrowing!\n";
                continue;
            }
            for (auto b : availableBooks)
            {
                std::cout << b->getId() << " - " << b->getTitle() << " by " << b->getAuthor() << "\n";
            }

            int bookId;
            std::cout << "Enter book ID to borrow: ";
            std::cin >> bookId;

            bool found = false;
            for (auto b : availableBooks)
            {
                if (b->getId() == bookId)
                {
                    b->issueBook(); // mark book as issued
                    memberAlice->borrowBook(bookId);
                    std::cout << "You borrowed: " << b->getTitle() << "\n";
                    PersistenceManager::saveBooks(lib.getBooks(), "data/books.csv"); // save immediately
                    found = true;
                    break;
                }
            }
            if (!found)
                std::cout << "Invalid book ID or book not available.\n";
        }

        else if (choice == 4)
        {
            Member *memberAlice = dynamic_cast<Member *>(m1);
            if (!memberAlice)
                continue;

            // Show member's borrowed books
            std::cout << "\nYour Borrowed Books:\n";
            for (int id : memberAlice->getBorrowedBooks())
            {
                Book *b = lib.findBook(id);
                if (b)
                    std::cout << b->getId() << " - " << b->getTitle() << " by " << b->getAuthor() << "\n";
            }

            int bookId;
            std::cout << "Enter book ID to return: ";
            std::cin >> bookId;

            Book *book = lib.findBook(bookId);
            if (book)
            {
                book->returnBook(); // mark as available
                memberAlice->returnBook(bookId);
                std::cout << "You returned: " << book->getTitle() << "\n";
                PersistenceManager::saveBooks(lib.getBooks(), "data/books.csv"); // save immediately
            }
            else
            {
                std::cout << "Invalid book ID.\n";
            }
        }

        else if (choice == 5)
        {
            PersistenceManager::saveBooks(lib.getBooks(), "data/books.csv");
            PersistenceManager::saveUsers(lib.getUsers(), "data/users.csv");
            break;
        }
        else
        {
            std::cout << "Invalid choice!\n";
        }
    }

    return 0;
}
