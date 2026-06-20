#include "Transaction.h"

// Parameterized Constructor: Initializes the transaction object
Transaction::Transaction(int transactionId, int userId, float amount,
    Type type, const string& category, const string& date)
    : transactionId(transactionId), userId(userId), amount(amount),
    type(type), category(category), date(date) {}

// --- GETTERS ---
int Transaction::getTransactionId() const { return transactionId; }
int Transaction::getUserId() const { return userId; }
float Transaction::getAmount() const { return amount; }
Transaction::Type Transaction::getType() const { return type; }
string Transaction::getCategory() const { return category; }
string Transaction::getDate() const { return date; }

// Utility function to format and print the transaction nicely
void Transaction::displayTransaction() const {
    cout << "Transaction ID: " << transactionId << endl;
    cout << "User ID: " << userId << endl;
    cout << "Amount: " << amount << endl;
    // We use a ternary operator here to print the enum as a readable string
    cout << "Type: " << (type == INCOME ? "INCOME" : "EXPENSE") << endl;
    cout << "Category: " << category << endl;
    cout << "Date: " << date << endl;
}