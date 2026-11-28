#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
private:
    int transactionId;
    int fromAccount;
    int toAccount;
    std::string type;
    double amount;
    std::string timestamp;

public:
    Transaction(int id, int from, int to, const std::string& transactionType,
                double transactionAmount, const std::string& time);

    int getTransactionId() const;
    int getFromAccount() const;
    int getToAccount() const;
    std::string getType() const;
    double getAmount() const;
    std::string getTimestamp() const;
    void display() const;
};

#endif
