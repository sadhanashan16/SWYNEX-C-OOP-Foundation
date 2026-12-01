#include "SavingsAccount.h"

#include <iomanip>
#include <iostream>

SavingsAccount::SavingsAccount()
    : Account(), interestRate(0.0) {}

SavingsAccount::SavingsAccount(const std::string& accountNumber,
                               const std::string& holderName,
                               double initialBalance,
                               double interestRate)
    : Account(accountNumber, holderName, initialBalance), interestRate(0.0) {
    setInterestRate(interestRate);
}

double SavingsAccount::getInterestRate() const {
    return interestRate;
}

bool SavingsAccount::setInterestRate(double newRate) {
    if (newRate < 0.0) {
        std::cout << "[Validation Error] Interest rate cannot be negative.\n";
        return false;
    }
    interestRate = newRate;
    return true;
}

double SavingsAccount::applyInterest() {
    if (interestRate <= 0.0) {
        std::cout << "[Info] No interest applied (interest rate is 0.00%).\n";
        return 0.0;
    }
    double currentBalance = getBalance();
    if (currentBalance <= 0.0) {
        std::cout << "[Info] No interest applied (balance is $0.00).\n";
        return 0.0;
    }

    double interestEarned = currentBalance * (interestRate / 100.0);
    adjustBalance(interestEarned);
    std::cout << "[Success] Applied " << std::fixed << std::setprecision(2)
              << interestRate << "% interest (+$" << interestEarned << ") to "
              << getAccountNumber() << ". New balance: $" << getBalance() << '\n';
    return interestEarned;
}

void SavingsAccount::displayDetails() const {
    std::cout << "Account Type   : Savings Account\n";
    Account::displayDetails();
    std::cout << "Interest Rate  : " << std::fixed << std::setprecision(2)
              << interestRate << "%\n";
}
