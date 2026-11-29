#include "Branch.h"
#include "Exceptions.h"
#include <algorithm>

Branch::Branch(std::string id, std::string name, std::string location)
    : id_(std::move(id)), name_(std::move(name)), location_(std::move(location)) {
    if (name_.empty() || location_.empty())
        throw InvalidInputException("Branch name and location cannot be empty.");
    if (name_.find('|') != std::string::npos || location_.find('|') != std::string::npos)
        throw InvalidInputException("Branch name and location cannot contain the '|' character.");
}

void Branch::addAccount(Account* account) { accounts_.push_back(account); }

void Branch::removeAccount(const Account* account) {
    accounts_.erase(std::remove(accounts_.begin(), accounts_.end(), account), accounts_.end());
}

std::string Branch::serialize() const { return id_ + "|" + name_ + "|" + location_; }
