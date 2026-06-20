#include <fstream>
#include <sstream>
#include <iostream>
#include "Account.h"
#include "utils.h"
#include "Transaction.h"
// Investment.h and Loan.h are already included via Account.h

using namespace std;

// --- CONSTRUCTOR ---
Account::Account(int id, string name, double balance, double assets) {
    accountID = id;
    accountName = name;
    currentBalance = balance;
    totalAssets = assets;
    creationDate = getCurrentDate();
    lastUpdated = creationDate;
    active = true;
    leftChild = rightChild = nullptr;

    // Initialize Transaction storage
    txCount = 0;
    for (int i = 0; i < MAX_TX; ++i) {
        transactions[i] = nullptr;
    }
    
    // Initialize Investment storage
    invCount = 0;
    for (int i = 0; i < MAX_INV; ++i) {
        investments[i] = nullptr;
    }
    
    // Initialize Loan storage
    loanCount = 0;
    for (int i = 0; i < MAX_LOANS; ++i) {
        loans[i] = nullptr;
    }
}

// --- BASIC GETTERS ---
int Account::getAccountID() { return accountID; }
double Account::getBalance() { return currentBalance; }
bool Account::isActive() { return active; }

// --- BANKING LOGIC ---
void Account::deposit(double amount) {
    if (amount > 0) {
        currentBalance += amount;
        lastUpdated = getCurrentDate();
    }
}

bool Account::canWithdraw(double amount) {
    return amount > 0 && amount <= currentBalance;
}

bool Account::withdraw(double amount) {
    if (canWithdraw(amount)) {
        currentBalance -= amount;
        lastUpdated = getCurrentDate();
        return true;
    }
    return false;
}

double Account::calculateNetWorth() {
    return currentBalance + totalAssets;
}

void Account::displayAccount() {
    cout << "ID: " << accountID
         << " | Name: " << accountName
         << " | Balance: " << currentBalance
         << " | Assets: " << totalAssets
         << " | Net Worth: " << calculateNetWorth()
         << " | Created: " << creationDate
         << " | Last Updated: " << lastUpdated
         << endl;
}

// ==========================================
//        TRANSACTION MANAGEMENT
// ==========================================

void Account::addTransaction(const Transaction& t) {
    if (txCount >= MAX_TX) {
        cout << "Cannot add more transactions, storage full." << endl;
        return;
    }

    transactions[txCount] = new Transaction(t);
    txCount++;

    Transaction::Type type = t.getType();         
    double amount = t.getAmount();      

    if (type == Transaction::INCOME) {
        currentBalance += amount;
    } else if (type == Transaction::EXPENSE) {
        currentBalance -= amount;
    }

    lastUpdated = getCurrentDate();
    cout << "Transaction added to account. New balance: " << currentBalance << endl;
}

void Account::displayAllTransactions() const {
    if (txCount == 0) {
        cout << "No transactions in this account." << endl;
        return;
    }
    for (int i = 0; i < txCount; ++i) {
        cout << "\n--- Transaction " << (i + 1) << " ---" << endl;
        transactions[i]->displayTransaction();
    }
}

Transaction* Account::searchTransactionById(int id) {
    for (int i = 0; i < txCount; ++i) {
        if (transactions[i]->getTransactionId() == id) {
            return transactions[i];
        }
    }
    return nullptr;
}

void Account::saveTransactionsToFile(const string& filename) const {
    ofstream out(filename, ios::app);  // append mode
    if (!out) {
        cout << "Could not open " << filename << " for writing.\n";
        return;
    }

    for (int i = 0; i < txCount; ++i) {
        Transaction* t = transactions[i];
        out << t->getTransactionId() << ','
            << t->getUserId() << ','
            << t->getAmount() << ','
            << (t->getType() == Transaction::INCOME ? 0 : 1) << ','
            << t->getCategory() << ','
            << t->getDate() << '\n';
    }
}

void Account::loadTransactionsFromFile(const string& filename, int userId) {
    ifstream in(filename);
    if (!in) return;

    txCount = 0;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string field;

        int txId, uid, ttype;
        float amount;
        string category, date;

        getline(ss, field, ','); txId = stoi(field);
        getline(ss, field, ','); uid  = stoi(field);
        getline(ss, field, ','); amount = stof(field);
        getline(ss, field, ','); ttype  = stoi(field);
        getline(ss, category, ',');
        getline(ss, date);

        if (uid != userId) continue;

        Transaction::Type type = (ttype == 0) ? Transaction::INCOME : Transaction::EXPENSE;
        Transaction t(txId, uid, amount, type, category, date);
        addTransaction(t);   
    }
}

// ==========================================
//        INVESTMENT MANAGEMENT
// ==========================================

void Account::addInvestment(const Investment& inv) {
    if (invCount >= MAX_INV) {
        cout << "Cannot add more investments, storage full." << endl;
        return;
    }
    investments[invCount] = new Investment(inv);
    invCount++;
    
    // Add to totalAssets for net worth
    totalAssets += inv.getCurrentValue() > 0 ? inv.getCurrentValue() : inv.getAmount();
    lastUpdated = getCurrentDate();
    
    cout << "Investment added. Net worth now: " << calculateNetWorth() << endl;
}

void Account::displayAllInvestments() const {
    if (invCount == 0) {
        cout << "No investments in this account." << endl;
        return;
    }
    for (int i = 0; i < invCount; ++i) {
        cout << "\n--- Investment " << (i + 1) << " ---" << endl;
        investments[i]->displayInvestment();
    }
}

Investment* Account::searchInvestmentById(int id) {
    for (int i = 0; i < invCount; ++i) {
        if (investments[i]->getInvestmentId() == id) {
            return investments[i];
        }
    }
    return nullptr;
}

void Account::saveInvestmentsToFile(const string& filename) const {
    ofstream out(filename, ios::app);  // append mode
    if (!out) {
        cout << "Could not open " << filename << " for writing.\n";
        return;
    }

    for (int i = 0; i < invCount; ++i) {
        Investment* inv = investments[i];
        out << inv->getInvestmentId() << ','
            << inv->getUserId() << ','
            << inv->getAmount() << ','
            << static_cast<int>(inv->getType()) << ',' 
            << inv->getAssetName() << ','
            << inv->getDate() << ','
            << inv->getUnits() << ','
            << inv->getCurrentValue()
            << '\n';
    }
}

void Account::loadInvestmentsFromFile(const string& filename, int userId) {
    ifstream in(filename);
    if (!in) return; 

    invCount = 0;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string field;

        int invId, uid, ttype;
        float amount, units, currentValue;
        string assetName, date;

        getline(ss, field, ','); invId = stoi(field);
        getline(ss, field, ','); uid   = stoi(field);
        getline(ss, field, ','); amount = stof(field);
        getline(ss, field, ','); ttype  = stoi(field);
        getline(ss, assetName, ',');
        getline(ss, date, ',');
        getline(ss, field, ','); units = stof(field);
        getline(ss, field);      currentValue = stof(field);

        if (uid != userId) continue;

        Investment::Type type = 
            (ttype == 0) ? Investment::PSX : 
            (ttype == 1) ? Investment::CRYPTO : 
            (ttype == 2) ? Investment::REAL_ESTATE : 
                           Investment::METAL;

        Investment inv(invId, uid, amount, type, assetName, date, units, currentValue);
        addInvestment(inv);   
    }
}

// ==========================================
//        LOAN MANAGEMENT
// ==========================================

void Account::addLoan(const Loan& loan) {
    if (loanCount >= MAX_LOANS) {
        cout << "Cannot add more loans, storage full." << endl;
        return;
    }
    loans[loanCount] = new Loan(loan);
    loanCount++;
    cout << "Loan added to account." << endl;
}

void Account::displayAllLoans() const {
    if (loanCount == 0) {
        cout << "No loans for this account." << endl;
        return;
    }
    for (int i = 0; i < loanCount; ++i) {
        cout << "\n--- Loan " << (i + 1) << " ---\n";
        loans[i]->getLoanDetails();
    }
}

Loan* Account::searchLoanById(int id) {
    for (int i = 0; i < loanCount; ++i) {
        if (loans[i]->getLoanId() == id) {
            return loans[i];
        }
    }
    return nullptr;
}

void Account::saveLoansToFile(const string& filename) const {
    ofstream out(filename, ios::app);  // append mode
    if (!out) {
        cout << "Could not open " << filename << " for writing.\n";
        return;
    }

    for (int i = 0; i < loanCount; ++i) {
        Loan* l = loans[i];
        out << l->getLoanId() << ','
            << l->getUserId() << ','
            << l->getLoanAmount() << ','
            << l->getInterestRate() << ','
            << l->getStartDate() << ','
            << l->getEndDate() << ','
            << l->getRemainingAmount()
            << '\n';
    }
}

void Account::loadLoansFromFile(const string& filename, int userId) {
    ifstream in(filename);
    if (!in) return; 

    loanCount = 0;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string field;

        int loanId, uid;
        float loanAmount, interestRate, remainingAmount;
        string startDate, endDate;

        getline(ss, field, ','); loanId      = stoi(field);
        getline(ss, field, ','); uid         = stoi(field);
        getline(ss, field, ','); loanAmount  = stof(field);
        getline(ss, field, ','); interestRate = stof(field);
        getline(ss, startDate, ',');
        getline(ss, endDate,   ',');
        getline(ss, field);    remainingAmount = stof(field);

        if (uid != userId) continue;

        Loan loan(loanId, uid, loanAmount, interestRate, startDate, endDate);
        // Safely overwrite remaining amount to match the saved value
        loan.repayLoan(loan.getLoanAmount() - remainingAmount); 

        addLoan(loan);
    }
}