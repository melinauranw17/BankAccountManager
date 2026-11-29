#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

class Account;

// Abstract base class for everybody who can log in (Admin, Customer).
class User {
public:
    User(std::string id, std::string name, std::string passwordHash);
    virtual ~User() = default;

    // What differs between user types
    virtual std::string getRole() const = 0;
    virtual std::vector<int> allowedOptions() const = 0;     // menu actions this role may use
    virtual bool canAccess(const Account& account) const = 0; // may this user operate on the account?

    bool canPerform(int option) const;
    bool checkPassword(const std::string& password) const;
    std::string serialize() const;                            // ROLE|id|name|passwordHash

    const std::string& getUserId() const { return userId_; }
    const std::string& getName() const { return name_; }

    static std::string hashPassword(const std::string& password);
    static void validatePassword(const std::string& password);

private:
    std::string userId_;
    std::string name_;
    std::string passwordHash_;
};

#endif
