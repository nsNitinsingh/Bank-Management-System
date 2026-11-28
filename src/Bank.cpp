#include "Bank.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <filesystem>
#include <limits>
#include <stdexcept>

namespace {
    void clearBadInput() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::string readLine(const std::string& prompt) {
        std::string value;
        std::cout << prompt;
        std::getline(std::cin, value);
        return value;
    }

    int readInt(const std::string& prompt) {
        int value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                clearBadInput();
                return value;
            }
            std::cout << "Please enter a valid whole number.\n";
            clearBadInput();
        }
    }

    double readDouble(const std::string& prompt) {
        double value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value && value >= 0) {
                clearBadInput();
                return value;
            }
            std::cout << "Please enter a valid non-negative amount.\n";
            clearBadInput();
        }
    }
}

Bank::Bank(const std::string& directory)
    : nextAccountId(1001), nextTransactionId(1), dataDirectory(directory) {
    std::filesystem::create_directories(dataDirectory);
    loadAccounts();
    loadTransactions();
}

std::string Bank::currentTimestamp() const {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    std::ostringstream out;
    out << std::put_time(local, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

void Bank::addTransaction(int from, int to, const std::string& type, double amount) {
    transactions.emplace_back(nextTransactionId++, from, to, type, amount, currentTimestamp());
    saveTransactions();
}

void Bank::createAccount() {
    std::string name = readLine("Enter account holder name: ");
    while (name.empty() || name.find('|') != std::string::npos) {
        std::cout << "Name cannot be empty or contain '|'.\n";
        name = readLine("Enter account holder name: ");
    }

    std::cout << "1. Savings\n2. Current\n";
    int choice = readInt("Choose account type: ");
    std::string type = (choice == 2) ? "Current" : "Savings";
    double opening = readDouble("Enter opening balance: ");

    int id = nextAccountId++;
    accounts.emplace(id, Account(id, name, type, opening));
    saveAccounts();
    std::cout << "Account created successfully. Account ID: " << id << "\n";
    if (opening > 0) addTransaction(0, id, "OPENING", opening);
}

void Bank::depositMoney() {
    int id = readInt("Enter account ID: ");
    auto it = accounts.find(id);
    if (it == accounts.end()) { std::cout << "Account not found.\n"; return; }

    double amount = readDouble("Enter deposit amount: ");
    if (amount <= 0) { std::cout << "Amount must be greater than zero.\n"; return; }
    it->second.deposit(amount);
    saveAccounts();
    addTransaction(0, id, "DEPOSIT", amount);
    std::cout << "Deposit successful. New balance: " << it->second.getBalance() << "\n";
}

void Bank::withdrawMoney() {
    int id = readInt("Enter account ID: ");
    auto it = accounts.find(id);
    if (it == accounts.end()) { std::cout << "Account not found.\n"; return; }

    double amount = readDouble("Enter withdrawal amount: ");
    try {
        it->second.withdraw(amount);
        saveAccounts();
        addTransaction(id, 0, "WITHDRAW", amount);
        std::cout << "Withdrawal successful. New balance: " << it->second.getBalance() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Transaction failed: " << e.what() << "\n";
    }
}

void Bank::transferMoney() {
    int from = readInt("Enter sender account ID: ");
    int to = readInt("Enter receiver account ID: ");
    if (from == to) { std::cout << "Sender and receiver must be different.\n"; return; }

    auto sender = accounts.find(from);
    auto receiver = accounts.find(to);
    if (sender == accounts.end() || receiver == accounts.end()) {
        std::cout << "One or both accounts were not found.\n"; return;
    }

    double amount = readDouble("Enter transfer amount: ");
    try {
        sender->second.withdraw(amount);
        receiver->second.deposit(amount);
        saveAccounts();
        addTransaction(from, to, "TRANSFER", amount);
        std::cout << "Transfer successful.\n";
    } catch (const std::exception& e) {
        std::cout << "Transfer failed: " << e.what() << "\n";
    }
}

void Bank::showAccount() const {
    int id = readInt("Enter account ID: ");
    auto it = accounts.find(id);
    if (it == accounts.end()) { std::cout << "Account not found.\n"; return; }
    std::cout << "\nAccount ID  Name                  Type        Balance\n";
    it->second.display();
}

void Bank::showAllAccounts() const {
    if (accounts.empty()) { std::cout << "No accounts available.\n"; return; }
    std::cout << "\nAccount ID  Name                  Type        Balance\n";
    for (const auto& item : accounts) item.second.display();
}

void Bank::showTransactionHistory() const {
    int id = readInt("Enter account ID: ");
    if (accounts.find(id) == accounts.end()) { std::cout << "Account not found.\n"; return; }

    bool found = false;
    std::cout << "\nID        Type          From        To          Amount      Date/Time\n";
    for (const auto& t : transactions) {
        if (t.getFromAccount() == id || t.getToAccount() == id) {
            t.display();
            found = true;
        }
    }
    if (!found) std::cout << "No transactions for this account.\n";
}

void Bank::showSortedAccounts() const {
    std::vector<Account> sorted;
    for (const auto& item : accounts) sorted.push_back(item.second);

    std::sort(sorted.begin(), sorted.end(),
        [](const Account& a, const Account& b) {
            return a.getBalance() > b.getBalance();
        });

    std::cout << "\nAccounts sorted by balance (high to low)\n";
    std::cout << "Account ID  Name                  Type        Balance\n";
    for (const auto& account : sorted) account.display();
}

void Bank::saveAccounts() const {
    std::ofstream file(dataDirectory + "/accounts.txt");
    if (!file) throw std::runtime_error("Could not save accounts file.");
    file << std::setprecision(17);
    for (const auto& item : accounts) {
        const Account& a = item.second;
        file << a.getAccountId() << '|' << a.getHolderName() << '|'
             << a.getAccountType() << '|' << a.getBalance() << '\n';
    }
}

void Bank::saveTransactions() const {
    std::ofstream file(dataDirectory + "/transactions.txt");
    if (!file) throw std::runtime_error("Could not save transactions file.");
    for (const auto& t : transactions) {
        file << t.getTransactionId() << '|' << t.getFromAccount() << '|'
             << t.getToAccount() << '|' << t.getType() << '|'
             << std::setprecision(17) << t.getAmount() << '|'
             << t.getTimestamp() << '\n';
    }
}

void Bank::loadAccounts() {
    std::ifstream file(dataDirectory + "/accounts.txt");
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idText, name, type, balanceText;
        if (std::getline(ss, idText, '|') && std::getline(ss, name, '|') &&
            std::getline(ss, type, '|') && std::getline(ss, balanceText)) {
            try {
                int id = std::stoi(idText);
                double balance = std::stod(balanceText);
                accounts.emplace(id, Account(id, name, type, balance));
                nextAccountId = std::max(nextAccountId, id + 1);
            } catch (...) { std::cerr << "Skipping invalid account record.\n"; }
        }
    }
}

void Bank::loadTransactions() {
    std::ifstream file(dataDirectory + "/transactions.txt");
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idText, fromText, toText, type, amountText, timestamp;
        if (std::getline(ss, idText, '|') && std::getline(ss, fromText, '|') &&
            std::getline(ss, toText, '|') && std::getline(ss, type, '|') &&
            std::getline(ss, amountText, '|') && std::getline(ss, timestamp)) {
            try {
                int id = std::stoi(idText);
                transactions.emplace_back(id, std::stoi(fromText), std::stoi(toText),
                                          type, std::stod(amountText), timestamp);
                nextTransactionId = std::max(nextTransactionId, id + 1);
            } catch (...) { std::cerr << "Skipping invalid transaction record.\n"; }
        }
    }
}
