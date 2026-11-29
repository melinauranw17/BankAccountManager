#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <vector>
#include "User.h"

class Account;

// A bank customer. Can only work with their own accounts.
// Holds pointers to its accounts (the Bank owns the account objects).
class Customer : public User {
public:
    Customer(std::string id, std::string name, std::string passwordHash);

    std::string getRole() const override { return "CUSTOMER"; }
    std::vector<int> allowedOptions() const override;
    bool canAccess(const Account& account) const override;

    void addAccount(Account* account);
    void removeAccount(const Account* account);
    const std::vector<Account*>& getAccounts() const { return accounts_; }

private:
    std::vector<Account*> accounts_;
};

#endif
