#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    int userId;
    std::string name;

public:
    User(int id, std::string n);
    virtual ~User() {}

    int getId() const;
    std::string getName() const;

    virtual void displayMenu() = 0;
    virtual std::string getType() const = 0;

    virtual std::string serialize() const;
};

#endif
