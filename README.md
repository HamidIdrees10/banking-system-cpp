# Banking System (C++)

A console-based banking application built in C++ using object-oriented programming. Supports multiple accounts, deposits, withdrawals, transfers, and persists data between runs using file handling.

## Features

- Create new bank accounts
- Deposit and withdraw funds with input validation
- Transfer funds between accounts
- View a single account or all accounts
- Delete an account
- **Data persistence** — accounts are saved to `accounts.txt` and reloaded automatically the next time the program runs
- Exception handling for invalid amounts, insufficient balance, and duplicate account numbers

## Tech Used

- C++ (STL: `vector`, file streams)
- Object-oriented design (encapsulation)

## How to Run

```bash
g++ -std=c++17 -o banking main.cpp
./banking
```

On Windows (using g++ / MinGW):
```bash
g++ -std=c++17 -o banking.exe main.cpp
banking.exe
```

## Sample Menu

```
------ Bank Menu ------
1. Open Account
2. Deposit
3. Withdraw
4. Transfer Funds
5. Display One Account
6. Display All Accounts
7. Delete Account
8. Save & Exit
```

## What I Learned

Building this project helped me practice encapsulation, working with `std::vector` for dynamic collections instead of fixed-size arrays, basic file I/O for data persistence, and using exceptions to handle invalid user input gracefully.
