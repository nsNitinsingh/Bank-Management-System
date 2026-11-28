#include "Account.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

Account::Account(int id, const std::string& name, const std::string& type, double openingBalance)
    : accountId(id), holderName(name), accountType(type), balance(openingBalance) {
    if (id <= 0 || name.empty() || openingBalance < 0)
        throw std::invalid_argument("Invalid account details.");
}

int Account::getAccountId() const { return accountId; }
std::string Account::getHolderName() const { return holderName; }
std::string Account::getAccountType() const { return accountType; }
double Account::getBalance() const { return balance; }

void Account::deposit(double amount) {
    if (amount <= 0) throw std::invalid_argument("Amount must be greater than zero.");
    balance += amount;
}

void Account::withdraw(double amount) {
    if (amount <= 0) throw std::invalid_argument("Amount must be greater than zero.");
    if (amount > balance) throw std::runtime_error("Insufficient balance.");
    balance -= amount;
}

void Account::setBalance(double newBalance) {
    if (newBalance < 0) throw std::invalid_argument("Balance cannot be negative.");
    balance = newBalance;
}

void Account::display() const {
    std::cout << std::left << std::setw(12) << accountId
              << std::setw(22) << holderName
              << std::setw(12) << accountType
              << std::fixed << std::setprecision(2) << balance << '\n';
}
