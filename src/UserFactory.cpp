#include "../include/UserFactory.h"

User* UserFactory::createUser(const std::string& type, int id, const std::string& name) {
    if (type == "Admin") return new Admin(id, name);
    if (type == "Member") return new Member(id, name);
    return nullptr;
}
