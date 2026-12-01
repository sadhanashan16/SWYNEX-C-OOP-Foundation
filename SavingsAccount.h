#ifndef SAVINGS_ACCOUNT_H
#define SAVINGS_ACCOUNT_H

#include "Account.h"

/**
 * @brief Derived class representing an interest-bearing savings account.
 *
 * Inherits account identity and balance management from Account and adds
 * an annual interest rate along with interest calculation behavior.
 */
class SavingsAccount : public Account {
private:
    double interestRate; // Annual interest rate as a percentage (e.g., 4.5 = 4.5%)

public:
    /// Default constructor calling Account's default constructor.
    SavingsAccount();

    /// Parameterized constructor delegating base initialization to Account.
    SavingsAccount(const std::string& accountNumber,
                   const std::string& holderName,
                   double initialBalance,
                   double interestRate);

    double getInterestRate() const;
    bool setInterestRate(double newRate);

    /// Calculates and credits interest based on the current positive balance.
    double applyInterest();

    void displayDetails() const override;
};

#endif // SAVINGS_ACCOUNT_H
