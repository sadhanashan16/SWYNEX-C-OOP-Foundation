# SWYNEX-C-OOP-Foundation — Bank Account Management System

A clean, console-based **Bank Account Management System** built in C++17 for **Internship Task 1: C++ OOP Foundation**.

The program runs two phases:
1. **Automated OOP Demonstration** — walks through constructors, initializer lists, encapsulation/validation, and inheritance with clear console output.
2. **Interactive Console Menu** — lets you deposit, withdraw, apply interest, and inspect account details interactively.

---

## File Structure

```text
SWYNEX-C-OOP-Foundation/
├── Account.h            # Base Account class declaration
├── Account.cpp          # Base Account class implementation
├── SavingsAccount.h     # SavingsAccount derived class declaration
├── SavingsAccount.cpp   # SavingsAccount derived class implementation
├── CurrentAccount.h     # CurrentAccount derived class declaration
├── CurrentAccount.cpp   # CurrentAccount derived class implementation
├── main.cpp             # Automated OOP demo + interactive console menu
├── .gitignore           # Ignores compiled binaries (*.exe, *.out, *.o)
└── README.md            # Project documentation and build instructions
```

---

## OOP Concepts Demonstrated

- **Classes & Objects (Header/Source Separation)**
  Each entity is cleanly separated into a `.h` interface and a `.cpp` implementation (`Account`, `SavingsAccount`, `CurrentAccount`), instantiated and exercised in `main.cpp`.
- **Constructors & Initializer Lists**
  Both default and parameterized constructors are provided in `Account`, `SavingsAccount`, and `CurrentAccount`. Derived constructors use **constructor initializer lists** (e.g., `: Account(accountNumber, holderName, initialBalance)`) to invoke the base `Account` constructor directly.
- **Encapsulation & Input Validation**
  `Account` keeps `accountNumber`, `holderName`, and `balance` `private`, exposing controlled access through public getters and validated setters/methods (rejecting empty names/account numbers, negative balances, non-positive deposits, and withdrawals that exceed the available balance or overdraft limit). Derived classes also keep their specialized fields (`interestRate`, `overdraftLimit`) `private`.
- **Simple Inheritance**
  - `SavingsAccount` publicly inherits from `Account`, adding `interestRate` and `applyInterest()`.
  - `CurrentAccount` publicly inherits from `Account`, adding `overdraftLimit` and overriding `withdraw()` to allow withdrawals up to `balance + overdraftLimit`.

---

## Build & Run Commands

Compile all `.cpp` files with C++17 enabled (`-std=c++17`):

### Windows (PowerShell / Command Prompt with MinGW `g++`)
```powershell
g++ -std=c++17 -Wall -Wextra Account.cpp SavingsAccount.cpp CurrentAccount.cpp main.cpp -o bank_app.exe
.\bank_app.exe
```

### Linux
```bash
g++ -std=c++17 -Wall -Wextra Account.cpp SavingsAccount.cpp CurrentAccount.cpp main.cpp -o bank_app
./bank_app
```

### macOS
```bash
g++ -std=c++17 -Wall -Wextra Account.cpp SavingsAccount.cpp CurrentAccount.cpp main.cpp -o bank_app
./bank_app
```
