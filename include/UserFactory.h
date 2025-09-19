#ifndef USERFACTORY_H
#define USERFACTORY_H

#include "User.h"
#include "Admin.h"
#include "Member.h"
#include <string>

class UserFactory {
public:
    static User* createUser(const std::string& type, int id, const std::string& name);
};

#endif
