# Bank Management System (C++)

A beginner-friendly, console-based banking application built with **C++17, OOP, STL, and file handling**.

## Features

- Create savings/current accounts with automatically generated account IDs
- Deposit and withdraw money
- Transfer money between accounts
- View one account or all accounts
- View account-specific transaction history
- Sort accounts by balance using STL algorithms
- Save and load accounts and transactions using text files
- Input validation and exception handling

## Project structure

```text
BankManagementSystem/
├── src/
│   ├── Account.h
│   ├── Account.cpp
│   ├── Transaction.h
│   ├── Transaction.cpp
│   ├── Bank.h
│   ├── Bank.cpp
│   └── main.cpp
├── data/
│   ├── accounts.txt
│   └── transactions.txt
├── .gitignore
├── Makefile
└── README.md
```

## Requirements

- A C++ compiler supporting C++17 (GCC, Clang, or Apple Clang)
- On macOS, the compiler bundled with Xcode Command Line Tools is sufficient

## Run using VS Code terminal

Open the project folder in VS Code, then run:

```bash
g++ -std=c++17 -Wall -Wextra src/*.cpp -o bank
./bank
```

On Windows (MinGW), run:

```bash
g++ -std=c++17 -Wall -Wextra src\*.cpp -o bank.exe
bank.exe
```

## Run using Make

```bash
make
./bank
```

To remove the compiled program:

```bash
make clean
```

## Data persistence

The program creates the `data` directory if it does not exist. Account and transaction data are saved in:

- `data/accounts.txt`
- `data/transactions.txt`

Keep these files in the project folder. The program loads them automatically the next time it starts.

## OOP and STL concepts demonstrated

- **Encapsulation:** Account and Transaction data members are private.
- **Abstraction:** Bank exposes operations such as deposit, withdrawal, and transfer.
- **Composition:** Bank manages Account and Transaction objects.
- **STL map:** Accounts are stored in `std::map<int, Account>` for key-based lookup.
- **STL vector:** Transactions are stored in `std::vector<Transaction>`.
- **STL sort:** Accounts are sorted by balance using `std::sort` and a lambda comparator.
- **File handling:** `ifstream` and `ofstream` load and save records.
- **Exception handling:** Invalid amounts and insufficient balance are handled with exceptions.

## Important limitations

This is an educational console project, not production banking software. It does not implement real authentication, encryption, multi-user access, database transactions, audit-grade logging, or protection against simultaneous updates. The file format is intentionally simple. Do not use real customer or financial data.

For a production-grade transfer, both balance changes and the transaction record must be committed atomically. This file-based demo does not provide that guarantee.
