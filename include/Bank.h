#ifndef BANK_H
#define BANK_H

#include <map>
#include <memory>
#include <string>
#include <vector>
#include "Account.h"
#include "Admin.h"
#include "Branch.h"
#include "Customer.h"
#include "User.h"

enum class AccountType { Savings, Checking };

// Owns all users, branches and accounts. Users and accounts are stored as
// base-class pointers so Admin/Customer and Savings/Checking are used polymorphically.
class Bank {
public:
    std::string addCustomer(const std::string& name, const std::string& password);
    std::string addAdmin(const std::string& name, const std::string& password);
    std::string addBranch(const std::string& name, const std::string& location);
    std::string openAccount(const std::string& customerId, const std::string& branchId,
                            AccountType type, double initialDeposit);
    void closeAccount(const std::string& accountNumber);

    void deposit(const std::string& accountNumber, double amount);
    void withdraw(const std::string& accountNumber, double amount);
    void transfer(const std::string& from, const std::string& to, double amount);
    void applyMonthEnd();

    User& getUser(const std::string& id);
    Customer& getCustomer(const std::string& id);
    const Customer& getCustomer(const std::string& id) const;
    Branch& getBranch(const std::string& id);
    const Branch& getBranch(const std::string& id) const;
    Account& getAccount(const std::string& number);
    const Account& getAccount(const std::string& number) const;

    std::vector<const Customer*> allCustomers() const;
    const std::vector<Account*>& accountsOf(const std::string& customerId) const;
    const std::vector<Account*>& accountsOfBranch(const std::string& branchId) const;

    bool hasUsers() const { return !users_.empty(); }
    const std::map<std::string, std::unique_ptr<User>>& users() const { return users_; }
    const std::map<std::string, Branch>& branches() const { return branches_; }
    const std::map<std::string, std::unique_ptr<Account>>& accounts() const { return accounts_; }

    // Used by FileStorage when loading saved data
    void restoreUser(std::unique_ptr<User> user);
    void restoreBranch(const Branch& branch);
    void restoreAccount(std::unique_ptr<Account> account);

private:
    static int numericSuffix(const std::string& id, size_t prefixLen);

    std::map<std::string, std::unique_ptr<User>> users_;
    std::map<std::string, Branch> branches_;
    std::map<std::string, std::unique_ptr<Account>> accounts_;
    int nextCustomer_ = 1;
    int nextAdmin_ = 1;
    int nextBranch_ = 1;
    int nextAccount_ = 1001;
};

#endif
