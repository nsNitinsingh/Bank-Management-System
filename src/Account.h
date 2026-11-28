#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

class Account {
private:
    int accountId;
    std::string holderName;
    std::string accountType;
    double balance;

public:
    Account(int id, const std::string& name, const std::string& type, double openingBalance);

    int getAccountId() const;
    std::string getHolderName() const;
    std::string getAccountType() const;
    double getBalance() const;

    void deposit(double amount);
    void withdraw(double amount);
    void setBalance(double newBalance);
    void display() const;
};

#endif
