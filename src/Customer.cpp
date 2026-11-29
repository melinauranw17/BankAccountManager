#include "Customer.h"
#include "Account.h"
#include "MenuOptions.h"
#include <algorithm>

Customer::Customer(std::string id, std::string name, std::string passwordHash)
    : User(std::move(id), std::move(name), std::move(passwordHash)) {}

std::vector<int> Customer::allowedOptions() const {
    return {OPT_LIST_BRANCHES, OPT_OPEN_ACCOUNT, OPT_DEPOSIT, OPT_WITHDRAW, OPT_TRANSFER,
            OPT_BALANCE, OPT_HISTORY, OPT_CUSTOMER_ACCOUNTS};
}

bool Customer::canAccess(const Account& account) const {
    return &account.getOwner() == this;       // customers may only use their own accounts
}

void Customer::addAccount(Account* account) { accounts_.push_back(account); }

void Customer::removeAccount(const Account* account) {
    accounts_.erase(std::remove(accounts_.begin(), accounts_.end(), account), accounts_.end());
}
