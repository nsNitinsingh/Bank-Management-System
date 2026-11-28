#include "Transaction.h"
#include <iostream>
#include <iomanip>

Transaction::Transaction(int id, int from, int to, const std::string& transactionType,
                         double transactionAmount, const std::string& time)
    : transactionId(id), fromAccount(from), toAccount(to), type(transactionType),
      amount(transactionAmount), timestamp(time) {}

int Transaction::getTransactionId() const { return transactionId; }
int Transaction::getFromAccount() const { return fromAccount; }
int Transaction::getToAccount() const { return toAccount; }
std::string Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; }
std::string Transaction::getTimestamp() const { return timestamp; }

void Transaction::display() const {
    std::cout << std::left << std::setw(10) << transactionId
              << std::setw(14) << type
              << std::setw(12) << fromAccount
              << std::setw(12) << toAccount
              << std::setw(12) << std::fixed << std::setprecision(2) << amount
              << timestamp << '\n';
}
