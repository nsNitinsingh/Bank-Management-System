#ifndef BANK_H
#define BANK_H

#include "Account.h"
#include "Transaction.h"
#include <map>
#include <vector>
#include <string>

class Bank {
private:
    std::map<int, Account> accounts;
    std::vector<Transaction> transactions;
    int nextAccountId;
    int nextTransactionId;
    std::string dataDirectory;

    std::string currentTimestamp() const;
    void addTransaction(int from, int to, const std::string& type, double amount);
    void saveAccounts() const;
    void saveTransactions() const;
    void loadAccounts();
    void loadTransactions();

public:
    explicit Bank(const std::string& directory = "data");

    void createAccount();
    void depositMoney();
    void withdrawMoney();
    void transferMoney();
    void showAccount() const;
    void showAllAccounts() const;
    void showTransactionHistory() const;
    void showSortedAccounts() const;
};

#endif
