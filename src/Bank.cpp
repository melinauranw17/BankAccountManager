#include "Bank.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

#include "Admin.h"
#include "BankException.h"
#include "CheckingAccount.h"
#include "SavingsAccount.h"
#include "Utils.h"

namespace {

const double DEFAULT_SAVINGS_RATE = 3.0;        // percent per year
const double DEFAULT_OVERDRAFT_LIMIT = 500.0;
const std::string::size_type MIN_PASSWORD_LENGTH = 4;

// Checks a text field: not empty and without the file separator '|'.
std::string requireText(const std::string& value, const std::string& field) {
    std::string clean = trim(value);
    if (clean.empty()) {
        throw InvalidInputException(field + " cannot be empty.");
    }
    if (clean.find('|') != std::string::npos) {
        throw InvalidInputException(field + " cannot contain the '|' character.");
    }
    return clean;
}

void requirePassword(const std::string& password) {
    if (password.size() < MIN_PASSWORD_LENGTH) {
        throw InvalidInputException("Password must have at least 4 characters.");
    }
}

// "C007" -> 7, "ACC1001" -> 1001
int numberPart(const std::string& id) {
    int number = 0;
    for (std::string::size_type i = 0; i < id.size(); ++i) {
        if (id[i] >= '0' && id[i] <= '9' && number < 100000000) {
            number = number * 10 + (id[i] - '0');
        }
    }
    return number;
}

std::string makeId(const std::string& prefix, int number, int width) {
    std::ostringstream out;
    out << prefix << std::setw(width) << std::setfill('0') << number;
    return out.str();
}

}  // namespace

Bank::Bank() : nextCustomer_(1), nextAdmin_(1), nextBranch_(1), nextAccount_(1001) {}

std::string Bank::addCustomer(const std::string& name, const std::string& password) {
    std::string cleanName = requireText(name, "Name");
    requirePassword(password);
    std::string id = makeId("C", nextCustomer_, 3);
    registerUser(std::unique_ptr<User>(
        new Customer(id, cleanName, User::hashPassword(password))));
    return id;
}

std::string Bank::addAdmin(const std::string& name, const std::string& password) {
    std::string cleanName = requireText(name, "Name");
    requirePassword(password);
    std::string id = makeId("A", nextAdmin_, 3);
    registerUser(std::unique_ptr<User>(
        new Admin(id, cleanName, User::hashPassword(password))));
    return id;
}

std::string Bank::addBranch(const std::string& name, const std::string& location) {
    std::string cleanName = requireText(name, "Branch name");
    std::string cleanLocation = requireText(location, "Branch location");
    std::string id = makeId("B", nextBranch_, 3);
    registerBranch(Branch(id, cleanName, cleanLocation));
    return id;
}

std::string Bank::openAccount(const std::string& customerId, const std::string& branchId,
                              const std::string& type, double deposit) {
    Customer& owner = getCustomer(customerId);
    Branch& branch = getBranch(branchId);
    if (deposit != 0.0 && !isValidAmount(deposit)) {
        throw InvalidAmountException("Initial deposit must be 0 or a positive amount.");
    }

    std::string number = makeId("ACC", nextAccount_, 4);
    std::unique_ptr<Account> account;
    if (type == "Savings") {
        account.reset(new SavingsAccount(number, &owner, &branch, 0.0, DEFAULT_SAVINGS_RATE));
    } else if (type == "Checking") {
        account.reset(new CheckingAccount(number, &owner, &branch, 0.0, DEFAULT_OVERDRAFT_LIMIT));
    } else {
        throw InvalidInputException("Account type must be Savings or Checking.");
    }

    registerAccount(std::move(account));
    if (deposit > 0.0) {
        getAccount(number).deposit(deposit);
    }
    return number;
}

void Bank::closeAccount(const std::string& number) {
    Account& account = getAccount(number);
    if (std::fabs(account.getBalance()) > 0.004) {
        throw InvalidInputException("Balance must be 0.00 before closing the account "
                                    "(current balance: " + formatMoney(account.getBalance()) + ").");
    }
    account.getOwner()->removeAccount(&account);
    account.getBranch()->removeAccount(&account);
    accounts_.erase(number);
}

void Bank::deposit(const std::string& number, double amount) {
    getAccount(number).deposit(amount);
}

void Bank::withdraw(const std::string& number, double amount) {
    getAccount(number).withdraw(amount);
}

void Bank::transfer(const std::string& from, const std::string& to, double amount) {
    if (from == to) {
        throw InvalidInputException("Cannot transfer to the same account.");
    }
    Account& source = getAccount(from);
    Account& target = getAccount(to);
    source.withdraw(amount, "TRANSFER_OUT");   // throws if the amount is invalid or too large
    target.deposit(amount, "TRANSFER_IN");
}

void Bank::applyMonthEnd() {
    for (std::map<std::string, std::unique_ptr<Account>>::iterator it = accounts_.begin();
         it != accounts_.end(); ++it) {
        Account* account = it->second.get();   // Account* -> the right applyMonthEnd() runs
        account->applyMonthEnd();
    }
}

User* Bank::findUser(const std::string& userId) const {
    std::map<std::string, std::unique_ptr<User>>::const_iterator it = users_.find(userId);
    if (it == users_.end()) {
        return nullptr;
    }
    return it->second.get();
}

Customer& Bank::getCustomer(const std::string& customerId) {
    User* user = findUser(customerId);
    if (user == nullptr || user->getRole() != "Customer") {
        throw CustomerNotFoundException("Customer not found: " + customerId);
    }
    return *static_cast<Customer*>(user);
}

Branch& Bank::getBranch(const std::string& branchId) {
    std::map<std::string, Branch>::iterator it = branches_.find(branchId);
    if (it == branches_.end()) {
        throw BranchNotFoundException("Branch not found: " + branchId);
    }
    return it->second;
}

Account& Bank::getAccount(const std::string& number) {
    std::map<std::string, std::unique_ptr<Account>>::iterator it = accounts_.find(number);
    if (it == accounts_.end()) {
        throw AccountNotFoundException("Account not found: " + number);
    }
    return *it->second;
}

bool Bank::hasUsers() const { return !users_.empty(); }

const std::map<std::string, std::unique_ptr<User>>& Bank::users() const { return users_; }
const std::map<std::string, Branch>& Bank::branches() const { return branches_; }
const std::map<std::string, std::unique_ptr<Account>>& Bank::accounts() const { return accounts_; }

void Bank::registerUser(std::unique_ptr<User> user) {
    std::string id = user->getUserId();
    if (users_.find(id) != users_.end()) {
        throw InvalidInputException("Duplicate user ID: " + id);
    }
    int number = numberPart(id);
    if (user->getRole() == "Admin") {
        if (number >= nextAdmin_) nextAdmin_ = number + 1;
    } else {
        if (number >= nextCustomer_) nextCustomer_ = number + 1;
    }
    users_[id] = std::move(user);
}

void Bank::registerBranch(const Branch& branch) {
    std::string id = branch.getId();
    if (branches_.find(id) != branches_.end()) {
        throw InvalidInputException("Duplicate branch ID: " + id);
    }
    int number = numberPart(id);
    if (number >= nextBranch_) nextBranch_ = number + 1;
    branches_.insert(std::make_pair(id, branch));
}

void Bank::registerAccount(std::unique_ptr<Account> account) {
    std::string number = account->getNumber();
    if (accounts_.find(number) != accounts_.end()) {
        throw InvalidInputException("Duplicate account number: " + number);
    }
    int counter = numberPart(number);
    if (counter >= nextAccount_) nextAccount_ = counter + 1;

    Account* raw = account.get();
    raw->getOwner()->addAccount(raw);
    raw->getBranch()->addAccount(raw);
    accounts_[number] = std::move(account);
}

