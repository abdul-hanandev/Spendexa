#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <iostream>
#include "Investment.h"
#include "Loan.h"  

using namespace std;

class Transaction;  // Forward declaration to prevent circular dependency issues

class Account {
private:
    int accountID;
    string accountName;
    double currentBalance;
    double totalAssets; // Used to calculate net worth
    string creationDate;
    string lastUpdated;
    bool active;

    // --- OOP COMPOSITION: Static Arrays ---
    // We use static arrays here to strictly cap active memory usage per session.
    static const int MAX_INV = 50;
    Investment* investments[MAX_INV];
    int invCount;

    static const int MAX_LOANS = 20;
    Loan* loans[MAX_LOANS];
    int loanCount;

    static const int MAX_TX = 100;
    Transaction* transactions[MAX_TX];
    int txCount;

public:
    // Pointers used by AccountBST to build the Binary Search Tree
    // (In strict OOP, these could be private with AccountBST as a 'friend class')
    Account* leftChild;
    Account* rightChild;

    // Constructor
    Account(int id, string name, double balance, double assets);

    // Basic Getters
    int getAccountID();
    double getBalance();
    bool isActive();

    // Core Banking Logic
    void deposit(double amount);
    bool canWithdraw(double amount);
    bool withdraw(double amount);
    double calculateNetWorth();
    void displayAccount();

    // --- TRANSACTION MANAGEMENT ---
    void addTransaction(const Transaction& t);
    void displayAllTransactions() const;
    Transaction* searchTransactionById(int id);
    void saveTransactionsToFile(const string& filename) const;
    void loadTransactionsFromFile(const string& filename, int userId);

    // --- INVESTMENT MANAGEMENT ---
    void addInvestment(const Investment& inv);
    void displayAllInvestments() const;
    Investment* searchInvestmentById(int id);
    void saveInvestmentsToFile(const string& filename) const;
    void loadInvestmentsFromFile(const string& filename, int userId);

    // --- LOAN MANAGEMENT ---
    void addLoan(const Loan& loan);
    void displayAllLoans() const;
    Loan* searchLoanById(int id);
    void saveLoansToFile(const string& filename) const;
    void loadLoansFromFile(const string& filename, int userId);
};

#endif
