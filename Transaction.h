#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include <string>

using namespace std;

class Transaction {
public:
    // Enum is a great way to restrict types to ONLY Income or Expense.
    enum Type { INCOME, EXPENSE };

private:
    // Encapsulated data
    int transactionId;
    int userId;
    float amount;
    Type type;
    string category;
    string date;

public:
    // Constructor
    Transaction(int transactionId, int userId, float amount,
        Type type, const string& category, const string& date);

    // Getters (Accessors)
    int getTransactionId() const;
    int getUserId() const;
    float getAmount() const;
    Type getType() const;
    string getCategory() const;
    string getDate() const;

    // Helper to print data to the console
    void displayTransaction() const;
};

#endif