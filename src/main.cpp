#include "Bank.h"
#include <iostream>
#include <limits>

int main() {
    Bank bank;

    while (true) {
        std::cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n"
                  << "1. Create account\n"
                  << "2. Deposit money\n"
                  << "3. Withdraw money\n"
                  << "4. Transfer money\n"
                  << "5. Check account details\n"
                  << "6. Show all accounts\n"
                  << "7. Transaction history\n"
                  << "8. Show accounts sorted by balance\n"
                  << "0. Exit\n";

        int choice;
        std::cout << "Enter your choice: ";
        if (!(std::cin >> choice)) {
            std::cout << "Please enter a valid menu option.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        try {
            switch (choice) {
                case 1: bank.createAccount(); break;
                case 2: bank.depositMoney(); break;
                case 3: bank.withdrawMoney(); break;
                case 4: bank.transferMoney(); break;
                case 5: bank.showAccount(); break;
                case 6: bank.showAllAccounts(); break;
                case 7: bank.showTransactionHistory(); break;
                case 8: bank.showSortedAccounts(); break;
                case 0: std::cout << "Thank you for using the Bank Management System.\n"; return 0;
                default: std::cout << "Invalid choice. Try again.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}
