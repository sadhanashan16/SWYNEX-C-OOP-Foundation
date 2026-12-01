#include "Account.h"
#include "CurrentAccount.h"
#include "SavingsAccount.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

namespace {

void printBanner(const std::string& title) {
    std::cout << "\n============================================================\n"
              << "  " << title << '\n'
              << "============================================================\n";
}

bool readInt(const std::string& prompt, int& outValue) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> outValue) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return true;
        }
        if (std::cin.eof()) {
            return false;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "[Input Error] Please enter a valid whole number.\n";
    }
}

bool readDouble(const std::string& prompt, double& outValue) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> outValue) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return true;
        }
        if (std::cin.eof()) {
            return false;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "[Input Error] Please enter a valid numeric amount.\n";
    }
}

Account* selectAccount(SavingsAccount& savings, CurrentAccount& current) {
    while (true) {
        std::cout << "Select Account:\n"
                  << "  1. Savings Account (" << savings.getAccountNumber() << ")\n"
                  << "  2. Current Account (" << current.getAccountNumber() << ")\n";
        int choice = 0;
        if (!readInt("Enter account choice (1 or 2): ", choice)) {
            return nullptr;
        }
        if (choice == 1) {
            return &savings;
        }
        if (choice == 2) {
            return &current;
        }
        std::cout << "[Input Error] Invalid selection. Choose 1 or 2.\n";
    }
}

void runAutomatedDemo() {
    printBanner("PART 1: AUTOMATED C++ OOP CONCEPTS DEMONSTRATION");

    // 1. Constructors (Default & Parameterized + Base Initializer Lists)
    std::cout << "\n[1] Constructors & Initializer Lists\n"
              << "------------------------------------------------------------\n";
    SavingsAccount defaultSavings;
    CurrentAccount defaultCurrent;
    std::cout << "Default SavingsAccount created via default constructor:\n";
    defaultSavings.displayDetails();
    std::cout << "\nDefault CurrentAccount created via default constructor:\n";
    defaultCurrent.displayDetails();

    SavingsAccount demoSavings("SAV-1001", "Aarav Sharma", 1000.00, 5.0);
    CurrentAccount demoCurrent("CUR-2001", "Priya Nair", 500.00, 300.00);
    std::cout << "\nParameterized SavingsAccount & CurrentAccount created:\n";
    demoSavings.displayDetails();
    std::cout << '\n';
    demoCurrent.displayDetails();

    // 2. Encapsulation & Validation
    std::cout << "\n[2] Encapsulation (Private Members, Getters/Setters & Validation)\n"
              << "------------------------------------------------------------\n";
    std::cout << "Reading private members via getters -> Holder: "
              << demoSavings.getHolderName()
              << ", Balance: $" << std::fixed << std::setprecision(2)
              << demoSavings.getBalance() << '\n';

    std::cout << "Testing setter validation (empty name & negative balance):\n";
    demoSavings.setHolderName("");
    demoSavings.setBalance(-250.00);

    std::cout << "Updating holder name validly via setter:\n";
    demoSavings.setHolderName("Aarav K. Sharma");
    std::cout << "Updated Holder Name: " << demoSavings.getHolderName() << '\n';

    std::cout << "Testing negative deposit & excessive withdrawal rejection:\n";
    demoSavings.deposit(-100.00);
    demoSavings.withdraw(5000.00);
    demoCurrent.withdraw(1000.00); // Exceeds 500 balance + 300 overdraft = 800

    // 3. Simple Inheritance & Specialized Derived Behavior
    std::cout << "\n[3] Simple Inheritance (SavingsAccount & CurrentAccount)\n"
              << "------------------------------------------------------------\n";
    std::cout << "SavingsAccount operations (deposit + applyInterest):\n";
    demoSavings.deposit(500.00);
    demoSavings.applyInterest();

    std::cout << "\nCurrentAccount operations (withdrawal using overdraft + deposit):\n";
    demoCurrent.withdraw(650.00); // Uses $150.00 of $300.00 overdraft
    demoCurrent.deposit(200.00);  // Restores balance to +$50.00

    // 4. Summary through Base Class Pointers
    std::cout << "\n[4] Final Automated Demo Summary\n"
              << "------------------------------------------------------------\n";
    const Account* accounts[] = {&demoSavings, &demoCurrent};
    for (const Account* acc : accounts) {
        acc->displayDetails();
        std::cout << '\n';
    }
}

void runInteractiveMenu(SavingsAccount& savings, CurrentAccount& current) {
    printBanner("PART 2: INTERACTIVE BANK ACCOUNT MANAGEMENT SYSTEM");
    std::cout << "Interactive accounts ready:\n"
              << "  - Savings : " << savings.getAccountNumber()
              << " (" << savings.getHolderName() << ")\n"
              << "  - Current : " << current.getAccountNumber()
              << " (" << current.getHolderName() << ")\n";

    while (true) {
        std::cout << "\n--- Main Menu ---\n"
                  << "1. Deposit\n"
                  << "2. Withdraw\n"
                  << "3. Apply Interest\n"
                  << "4. View Account Details\n"
                  << "0. Exit\n";

        int choice = -1;
        if (!readInt("Enter your choice: ", choice)) {
            std::cout << "\nExiting program.\n";
            break;
        }

        switch (choice) {
            case 1: {
                Account* selected = selectAccount(savings, current);
                if (selected == nullptr) {
                    return;
                }
                double amount = 0.0;
                if (!readDouble("Enter deposit amount: $", amount)) {
                    return;
                }
                selected->deposit(amount);
                break;
            }
            case 2: {
                Account* selected = selectAccount(savings, current);
                if (selected == nullptr) {
                    return;
                }
                double amount = 0.0;
                if (!readDouble("Enter withdrawal amount: $", amount)) {
                    return;
                }
                selected->withdraw(amount);
                break;
            }
            case 3: {
                std::cout << "Applying annual interest to Savings Account ("
                          << savings.getAccountNumber() << ")...\n";
                savings.applyInterest();
                break;
            }
            case 4: {
                Account* selected = selectAccount(savings, current);
                if (selected == nullptr) {
                    return;
                }
                std::cout << '\n';
                selected->displayDetails();
                break;
            }
            case 0:
                std::cout << "Thank you for using the Bank Account Management System. Goodbye!\n";
                return;
            default:
                std::cout << "[Input Error] Invalid menu choice. Please select 0-4.\n";
                break;
        }
    }
}

} // namespace

int main() {
    runAutomatedDemo();

    // Fresh accounts for the interactive console session
    SavingsAccount interactiveSavings("SAV-3001", "Demo Customer", 1000.00, 4.5);
    CurrentAccount interactiveCurrent("CUR-4001", "Demo Customer", 500.00, 300.00);
    runInteractiveMenu(interactiveSavings, interactiveCurrent);

    return 0;
}
