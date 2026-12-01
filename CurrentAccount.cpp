#include "CurrentAccount.h"

#include <iomanip>
#include <iostream>

CurrentAccount::CurrentAccount()
    : Account(), overdraftLimit(0.0) {}

CurrentAccount::CurrentAccount(const std::string& accountNumber,
                               const std::string& holderName,
                               double initialBalance,
                               double overdraftLimit)
    : Account(accountNumber, holderName, initialBalance), overdraftLimit(0.0) {
    setOverdraftLimit(overdraftLimit);
}

double CurrentAccount::getOverdraftLimit() const {
    return overdraftLimit;
}

bool CurrentAccount::setOverdraftLimit(double newLimit) {
    if (newLimit < 0.0) {
        std::cout << "[Validation Error] Overdraft limit cannot be negative.\n";
        return false;
    }
    overdraftLimit = newLimit;
    return true;
}

bool CurrentAccount::withdraw(double amount) {
    if (amount <= 0.0) {
        std::cout << "[Validation Error] Withdrawal amount must be greater than $0.00.\n";
        return false;
    }

    double availableFunds = getBalance() + overdraftLimit;
    if (amount > availableFunds) {
        std::cout << "[Validation Error] Withdrawal of $" << std::fixed
                  << std::setprecision(2) << amount << " exceeds available funds ($"
                  << availableFunds << " including $" << overdraftLimit
                  << " overdraft limit).\n";
        return false;
    }

    adjustBalance(-amount);
    std::cout << "[Success] Withdrew $" << std::fixed << std::setprecision(2)
              << amount << " from " << getAccountNumber()
              << ". New balance: $" << getBalance();
    if (getBalance() < 0.0) {
        std::cout << " (Overdraft in use)";
    }
    std::cout << '\n';
    return true;
}

void CurrentAccount::displayDetails() const {
    std::cout << "Account Type   : Current Account\n";
    Account::displayDetails();
    std::cout << "Overdraft Limit: $" << std::fixed << std::setprecision(2)
              << overdraftLimit << '\n'
              << "Available Funds: $" << std::fixed << std::setprecision(2)
              << (getBalance() + overdraftLimit) << '\n';
}
