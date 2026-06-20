#include <iostream>
#include <string>
#include "Fmenu.h"
#include"Budget.h"
#include "BudgetList.h"

using namespace std;

void financeMenu(AuthManager& auth, User* u, Account& userAccount,  BudgetList& budgets) {
    bool financeRunning = true;
    while (financeRunning && auth.getCurrentUser()) {
        cout << "\n==== FINANCE MENU ====\n";
        cout << "1. Add Transaction\n";
        cout << "2. View All Transactions\n";
        cout << "3. Search Transaction by ID\n";
        cout << "4. Back to Dashboard\n";
        cout << "Enter: ";

        int fch;
        cin >> fch;
        cin.ignore();

        if (fch == 1) {
            int txId;
            float amount;
            int ttype;
            string category, dateStr;

            cout << "Enter Transaction ID: ";
            cin >> txId;
            cout << "Enter Amount: ";
            cin >> amount;
            cout << "Type (0 = INCOME, 1 = EXPENSE): ";
            cin >> ttype;
            cin.ignore();

            cout << "Enter Category: ";
            getline(cin, category);
            cout << "Enter Date (YYYY-MM-DD): ";
            getline(cin, dateStr);

            Transaction::Type type = (ttype == 0)
                ? Transaction::INCOME
                : Transaction::EXPENSE;

            Transaction tx(txId, u->getUserId(), amount, type, category, dateStr);
            userAccount.addTransaction(tx);
            userAccount.saveTransactionsToFile("transactions.csv");

      
            // Budget hook: only for EXPENSE
if (tx.getType() == Transaction::EXPENSE) {
    Budget* b = budgets.findByAccountID(userAccount.getAccountID());
    if (b && b->canSpend(tx.getAmount())) {
        b->deduct(tx.getAmount());
        if (b->isNearLimit()) {
            cout << "Warning: You are near your budget limit!\n";
        }
    } else if (b) {
        cout << "This expense exceeds your budget or is outside the budget period.\n";
    }
}

        }
        else if (fch == 2) {
            userAccount.displayAllTransactions();
        }
        else if (fch == 3) {
            int txId;
            cout << "Enter Transaction ID to search: ";
            cin >> txId;
            cin.ignore();

            Transaction* found = userAccount.searchTransactionById(txId);
            if (found) found->displayTransaction();
            else cout << "Transaction not found.\n";
        }
        else if (fch == 4) {
            financeRunning = false;
        }
    }
}
