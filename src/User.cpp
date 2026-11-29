#include "User.h"
#include "Exceptions.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>

User::User(std::string id, std::string name, std::string passwordHash)
    : userId_(std::move(id)), name_(std::move(name)), passwordHash_(std::move(passwordHash)) {
    if (name_.empty())
        throw InvalidInputException("Name cannot be empty.");
    if (name_.find('|') != std::string::npos)
        throw InvalidInputException("Name cannot contain the '|' character.");
}

bool User::canPerform(int option) const {
    std::vector<int> opts = allowedOptions();            // virtual call
    return std::find(opts.begin(), opts.end(), option) != opts.end();
}

bool User::checkPassword(const std::string& password) const {
    return hashPassword(password) == passwordHash_;
}

std::string User::serialize() const {
    return getRole() + "|" + userId_ + "|" + name_ + "|" + passwordHash_;
}

// Simple 64-bit FNV-1a hash. Good enough to avoid storing plain-text passwords in a
// course project; a real bank would use a proper password-hashing library.
std::string User::hashPassword(const std::string& password) {
    std::uint64_t h = 1469598103934665603ULL;
    const std::string salted = "bam$" + password;
    for (unsigned char c : salted) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    char buf[17];
    std::snprintf(buf, sizeof(buf), "%016llx", static_cast<unsigned long long>(h));
    return buf;
}

void User::validatePassword(const std::string& password) {
    if (password.size() < 4)
        throw InvalidInputException("Password must be at least 4 characters.");
    if (password.find('|') != std::string::npos)
        throw InvalidInputException("Password cannot contain the '|' character.");
}
