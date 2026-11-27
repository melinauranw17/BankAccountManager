#include "Bank.h"
#include "CheckingAccount.h"
#include "Exceptions.h"
#include "SavingsAccount.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {
std::string makeId(const std::string& prefix, int n, int width) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%s%0*d", prefix.c_str(), width, n);
    return buf;
}
}

int Bank::numericSuffix(const std::string& id, size_t prefixLen) {
    try { return std::stoi(id.substr(prefixLen)); }
    catch (const std::exception&) { return 0; }
}

std::string Bank::addCustomer(const std::string& name, const std::string& password) {
    User::validatePassword(password);
    std::string id = makeId("C", nextCustomer_, 3);
    users_[id] = std::make_unique<Customer>(id, name, User::hashPassword(password));
    ++nextCustomer_;
    return id;
}

std::string Bank::addAdmin(const std::string& name, const std::string& password) {
    User::validatePassword(password);
    std::string id = makeId("A", nextAdmin_, 3);
    users_[id] = std::make_unique<Admin>(id, name, User::hashPassword(password));
    ++nextAdmin_;
    return id;
}

std::string Bank::addBranch(const std::string& name, const std::string& location) {
    std::string id = makeId("B", nextBranch_, 3);
    branches_.emplace(id, Branch(id, name, location));   // validates the input
    ++nextBranch_;
    return id;
}

std::string Bank::openAccount(const std::string& customerId, const std::string& branchId,
                              AccountType type, double initialDeposit) {
    Customer& owner = getCustomer(customerId);        // throws if missing
    Branch& branch = getBranch(branchId);             // throws if missing
    if (!std::isfinite(initialDeposit) || initialDeposit < 0.0)
        throw InvalidAmountException();

    std::string number = makeId("AC", nextAccount_, 0);
    std::unique_ptr<Account> acc;
    if (type == AccountType::Savings) acc = std::make_unique<SavingsAccount>(number, owner, branch);
    else                              acc = std::make_unique<CheckingAccount>(number, owner, branch);

    if (initialDeposit > 0.0) acc->deposit(initialDeposit);
    owner.addAccount(acc.get());
    branch.addAccount(acc.get());
    accounts_[number] = std::move(acc);
    ++nextAccount_;
    return number;
}

void Bank::closeAccount(const std::string& accountNumber) {
    Account& a = getAccount(accountNumber);
    if (std::fabs(a.getBalance()) > 0.004)
        throw BankException("Account can only be closed when its balance is exactly 0.00.");
    getCustomer(a.getOwnerId()).removeAccount(&a);
    getBranch(a.getBranchId()).removeAccount(&a);
    accounts_.erase(accountNumber);
}

User& Bank::getUser(const std::string& id) {
    auto it = users_.find(id);
    if (it == users_.end()) throw CustomerNotFoundException(id);
    return *it->second;
}

Customer& Bank::getCustomer(const std::string& id) {
    auto it = users_.find(id);
    Customer* c = (it == users_.end()) ? nullptr : dynamic_cast<Customer*>(it->second.get());
    if (!c) throw CustomerNotFoundException(id);
    return *c;
}

const Customer& Bank::getCustomer(const std::string& id) const {
    auto it = users_.find(id);
    const Customer* c = (it == users_.end()) ? nullptr : dynamic_cast<const Customer*>(it->second.get());
    if (!c) throw CustomerNotFoundException(id);
    return *c;
}

Branch& Bank::getBranch(const std::string& id) {
    auto it = branches_.find(id);
    if (it == branches_.end()) throw BranchNotFoundException(id);
    return it->second;
}

const Branch& Bank::getBranch(const std::string& id) const {
    auto it = branches_.find(id);
    if (it == branches_.end()) throw BranchNotFoundException(id);
    return it->second;
}

Account& Bank::getAccount(const std::string& number) {
    auto it = accounts_.find(number);
    if (it == accounts_.end()) throw AccountNotFoundException(number);
    return *it->second;
}

const Account& Bank::getAccount(const std::string& number) const {
    auto it = accounts_.find(number);
    if (it == accounts_.end()) throw AccountNotFoundException(number);
    return *it->second;
}

std::vector<const Customer*> Bank::allCustomers() const {
    std::vector<const Customer*> result;
    for (const auto& [id, user] : users_)
        if (const Customer* c = dynamic_cast<const Customer*>(user.get())) result.push_back(c);
    return result;
}

const std::vector<Account*>& Bank::accountsOf(const std::string& customerId) const {
    return getCustomer(customerId).getAccounts();
}

const std::vector<Account*>& Bank::accountsOfBranch(const std::string& branchId) const {
    return getBranch(branchId).getAccounts();
}

void Bank::deposit(const std::string& accountNumber, double amount) {
    getAccount(accountNumber).deposit(amount);
}

void Bank::withdraw(const std::string& accountNumber, double amount) {
    getAccount(accountNumber).withdraw(amount);
}

void Bank::transfer(const std::string& from, const std::string& to, double amount) {
    if (from == to) throw InvalidInputException("Cannot transfer to the same account.");
    Account& src = getAccount(from);
    Account& dst = getAccount(to);
    src.withdraw(amount, "TRANSFER_OUT");   // throws before anything changes if it fails
    dst.deposit(amount, "TRANSFER_IN");
}

void Bank::applyMonthEnd() {
    for (auto& [num, acc] : accounts_)
        acc->applyMonthEnd();                // polymorphic call
}

void Bank::restoreUser(std::unique_ptr<User> user) {
    const std::string id = user->getUserId();
    if (dynamic_cast<Customer*>(user.get()))
        nextCustomer_ = std::max(nextCustomer_, numericSuffix(id, 1) + 1);
    else
        nextAdmin_ = std::max(nextAdmin_, numericSuffix(id, 1) + 1);
    users_[id] = std::move(user);
}

void Bank::restoreBranch(const Branch& b) {
    branches_.emplace(b.getId(), b);
    nextBranch_ = std::max(nextBranch_, numericSuffix(b.getId(), 1) + 1);
}

void Bank::restoreAccount(std::unique_ptr<Account> a) {
    nextAccount_ = std::max(nextAccount_, numericSuffix(a->getNumber(), 2) + 1);
    getCustomer(a->getOwnerId()).addAccount(a.get());
    getBranch(a->getBranchId()).addAccount(a.get());
    std::string key = a->getNumber();
    accounts_[key] = std::move(a);
}
