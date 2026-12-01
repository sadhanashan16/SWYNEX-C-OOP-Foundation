#include "Account.h"

#include <iomanip>
#include <iostream>

Account::Account()
    : accountNumber("0000"), holderName("Unnamed Holder"), balance(0.0) {}

Account::Account(const std::string& accountNumber,
                 const std::string& holderName,
                 double initialBalance)
    : accountNumber("0000"), holderName("Unnamed Holder"), balance(0.0) {
    setAccountNumber(accountNumber);
    setHolderName(holderName);
    if (!setBalance(initialBalance)) {
        std::cout << "[Validation] Initial balance reset to $0.00.\n";
    }
}

void Account::adjustBalance(double delta) {
    balance += delta;
}

std::string Account::getAccountNumber() const {
    return accountNumber;
}

std::string Account::getHolderName() const {
    return holderName;
}

double Account::getBalance() const {
    return balance;
}

bool Account::setAccountNumber(const std::string& newAccountNumber) {
    if (newAccountNumber.empty()) {
        std::cout << "[Validation Error] Account number cannot be empty.\n";
        return false;
    }
    accountNumber = newAccountNumber;
    return true;
}

bool Account::setHolderName(const std::string& newHolderName) {
    if (newHolderName.empty()) {
        std::cout << "[Validation Error] Account holder name cannot be empty.\n";
        return false;
    }
    holderName = newHolderName;
    return true;
}

bool Account::setBalance(double newBalance) {
    if (newBalance < 0.0) {
        std::cout << "[Validation Error] Balance cannot be negative ($"
                  << std::fixed << std::setprecision(2) << newBalance << " rejected).\n";
        return false;
    }
    balance = newBalance;
    return true;
}

bool Account::deposit(double amount) {
    if (amount <= 0.0) {
        std::cout << "[Validation Error] Deposit amount must be greater than $0.00.\n";
        return false;
    }
    balance += amount;
    std::cout << "[Success] Deposited $" << std::fixed << std::setprecision(2)
              << amount << " into " << accountNumber
              << ". New balance: $" << balance << '\n';
    return true;
}

bool Account::withdraw(double amount) {
    if (amount <= 0.0) {
        std::cout << "[Validation Error] Withdrawal amount must be greater than $0.00.\n";
        return false;
    }
    if (amount > balance) {
        std::cout << "[Validation Error] Insufficient funds in " << accountNumber
                  << ". Requested $" << std::fixed << std::setprecision(2)
                  << amount << ", available $" << balance << ".\n";
        return false;
    }
    balance -= amount;
    std::cout << "[Success] Withdrew $" << std::fixed << std::setprecision(2)
              << amount << " from " << accountNumber
              << ". New balance: $" << balance << '\n';
    return true;
}

void Account::displayDetails() const {
    std::cout << "Account Number : " << accountNumber << '\n'
              << "Holder Name    : " << holderName << '\n'
              << "Balance        : $" << std::fixed << std::setprecision(2)
              << balance << '\n';
}
