#include "../include/User.h"

User::User(int id, std::string n) : userId(id), name(n) {}
int User::getId() const { return userId; }
std::string User::getName() const { return name; }

std::string User::serialize() const {
    return std::to_string(userId) + "," + name + "," + getType();
}
