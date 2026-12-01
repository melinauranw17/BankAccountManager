#ifndef BANK_EXCEPTION_H
#define BANK_EXCEPTION_H

#include <stdexcept>
#include <string>

// Base class of every custom exception in this project.
class BankException : public std::runtime_error {
public:
    explicit BankException(const std::string& msg) : std::runtime_error(msg) {}
};

class InsufficientFundsException : public BankException {
public:
    explicit InsufficientFundsException(const std::string& msg) : BankException(msg) {}
};

class InvalidAmountException : public BankException {
public:
    explicit InvalidAmountException(const std::string& msg) : BankException(msg) {}
};

class InvalidInputException : public BankException {
public:
    explicit InvalidInputException(const std::string& msg) : BankException(msg) {}
};

class AccountNotFoundException : public BankException {
public:
    explicit AccountNotFoundException(const std::string& msg) : BankException(msg) {}
};

class CustomerNotFoundException : public BankException {
public:
    explicit CustomerNotFoundException(const std::string& msg) : BankException(msg) {}
};

class BranchNotFoundException : public BankException {
public:
    explicit BranchNotFoundException(const std::string& msg) : BankException(msg) {}
};

class AuthenticationException : public BankException {
public:
    explicit AuthenticationException(const std::string& msg) : BankException(msg) {}
};

class PermissionDeniedException : public BankException {
public:
    explicit PermissionDeniedException(const std::string& msg) : BankException(msg) {}
};

class FileException : public BankException {
public:
    explicit FileException(const std::string& msg) : BankException(msg) {}
};

#endif
