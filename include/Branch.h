#ifndef BRANCH_H
#define BRANCH_H

#include <string>
#include <vector>

class Account;

// A physical bank branch. Holds pointers to the accounts opened there.
class Branch {
public:
    Branch(std::string id, std::string name, std::string location);

    const std::string& getId() const { return id_; }
    const std::string& getName() const { return name_; }
    const std::string& getLocation() const { return location_; }

    void addAccount(Account* account);
    void removeAccount(const Account* account);
    const std::vector<Account*>& getAccounts() const { return accounts_; }

    std::string serialize() const;

private:
    std::string id_;
    std::string name_;
    std::string location_;
    std::vector<Account*> accounts_;
};

#endif
