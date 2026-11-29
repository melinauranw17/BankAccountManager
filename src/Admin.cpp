#include "Admin.h"
#include "MenuOptions.h"

Admin::Admin(std::string id, std::string name, std::string passwordHash)
    : User(std::move(id), std::move(name), std::move(passwordHash)) {}

std::vector<int> Admin::allowedOptions() const {
    return {OPT_CREATE_CUSTOMER, OPT_LIST_CUSTOMERS, OPT_CREATE_BRANCH, OPT_LIST_BRANCHES,
            OPT_OPEN_ACCOUNT, OPT_DEPOSIT, OPT_WITHDRAW, OPT_TRANSFER, OPT_BALANCE, OPT_HISTORY,
            OPT_CUSTOMER_ACCOUNTS, OPT_BRANCH_ACCOUNTS, OPT_MONTH_END, OPT_CLOSE_ACCOUNT,
            OPT_CREATE_ADMIN};
}
