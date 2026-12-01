#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

/**
 * @brief Base class representing a generic bank account.
 *
 * Demonstrates encapsulation by keeping account data private and exposing
 * validated public getters, setters, and banking operations.
 */
class Account {
private:
    std::string accountNumber;
    std::string holderName;
    double balance;

protected:
    /**
     * @brief Adjusts the account balance by a signed delta.
     *
     * Exposed only to derived classes so specialized accounts (such as
     * CurrentAccount with overdraft support) can update the private balance
     * after enforcing their own rules.
     */
    void adjustBalance(double delta);

public:
    /// Default constructor initializing an empty account.
    Account();

    /// Parameterized constructor with input validation.
    Account(const std::string& accountNumber,
            const std::string& holderName,
            double initialBalance = 0.0);

    virtual ~Account() = default;

    // Getters
    std::string getAccountNumber() const;
    std::string getHolderName() const;
    double getBalance() const;

    // Setters with validation
    bool setAccountNumber(const std::string& newAccountNumber);
    bool setHolderName(const std::string& newHolderName);
    bool setBalance(double newBalance);

    // Core banking operations
    virtual bool deposit(double amount);
    virtual bool withdraw(double amount);
    virtual void displayDetails() const;
};

#endif // ACCOUNT_H
