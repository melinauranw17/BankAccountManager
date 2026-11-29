#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

// Bank staff: can manage customers, branches and every account.
class Admin : public User {
public:
    Admin(std::string id, std::string name, std::string passwordHash);

    std::string getRole() const override { return "ADMIN"; }
    std::vector<int> allowedOptions() const override;
    bool canAccess(const Account&) const override { return true; }
};

#endif
