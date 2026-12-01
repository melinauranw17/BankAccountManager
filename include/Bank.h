#ifndef BANK_H
#define BANK_H

#include <map>
#include <memory>
#include <string>

#include "Account.h"
#include "Branch.h"
#include "Customer.h"
#include "User.h"

// The central class: owns all users, branches and accounts (composition).
class Bank {
private:
    std::map<std::string, std::unique_ptr<User>> users_;
    std::map<std::string, Branch> branches_;
    std::map<std::string, std::unique_ptr<Account>> accounts_;

    // Counters used to create new IDs (C001, A001, B001, ACC1001).
    int nextCustomer_;
    int nextAdmin_;
    int nextBranch_;
    int nextAccount_;

public:
    Bank();

    // Operations (each one returns the new ID where an ID is created).
    std::string addCustomer(const std::string& name, const std::string& password);
    std::string addAdmin(const std::string& name, const std::string& password);
    std::string addBranch(const std::string& name, const std::string& location);
    std::string openAccount(const std::string& customerId, const std::string& branchId,
                            const std::string& type, double deposit);
    void closeAccount(const std::string& number);
    void deposit(const std::string& number, double amount);
    void withdraw(const std::string& number, double amount);
    void transfer(const std::string& from, const std::string& to, double amount);
    void applyMonthEnd();

    // Lookups (throw a *NotFoundException when the item does not exist).
    User* findUser(const std::string& userId) const;   // returns nullptr if not found
    Customer& getCustomer(const std::string& customerId);
    Branch& getBranch(const std::string& branchId);
    Account& getAccount(const std::string& number);

    bool hasUsers() const;
    const std::map<std::string, std::unique_ptr<User>>& users() const;
    const std::map<std::string, Branch>& branches() const;
    const std::map<std::string, std::unique_ptr<Account>>& accounts() const;

    // Used by FileStorage to put loaded objects back into the bank.
    void registerUser(std::unique_ptr<User> user);
    void registerBranch(const Branch& branch);
    void registerAccount(std::unique_ptr<Account> account);
};

#endif







