#ifndef CURRENT_ACCOUNT_H
#define CURRENT_ACCOUNT_H

#include "Account.h"

/**
 * @brief Derived class representing a current (checking) account with overdraft.
 *
 * Inherits core properties from Account and overrides withdraw() to permit
 * withdrawals up to balance + overdraftLimit.
 */
class CurrentAccount : public Account {
private:
    double overdraftLimit;

public:
    /// Default constructor calling Account's default constructor.
    CurrentAccount();

    /// Parameterized constructor delegating base initialization to Account.
    CurrentAccount(const std::string& accountNumber,
                   const std::string& holderName,
                   double initialBalance,
                   double overdraftLimit);

    double getOverdraftLimit() const;
    bool setOverdraftLimit(double newLimit);

    /// Withdraws funds up to (balance + overdraftLimit).
    bool withdraw(double amount) override;

    void displayDetails() const override;
};

#endif // CURRENT_ACCOUNT_H
