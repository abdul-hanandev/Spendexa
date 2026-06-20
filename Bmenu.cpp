#include <iostream>
#include "Bmenu.h"
#include "utils.h"
#include "user.h"
using namespace std;

void budgetMenu(AuthManager& auth, Account& acc, BudgetList& budgets) {
    User* u = auth.getCurrentUser();
    if (!u) return;

    bool run = true;
    while (run && auth.getCurrentUser()) {
        cout << "\n==== BUDGET MENU ====\n";
        cout << "1. Create / Update Budget\n";
        cout << "2. View Budget for This Account\n";
        cout << "3. View All Budgets\n";
        cout << "4. Back to Dashboard\n";
        cout << "Enter: ";
        int ch;
        cin >> ch;
        cin.ignore();

        if (ch == 1) {
            int bID;
            double startAmt;
            string startD, endD;

            cout << "Enter Budget ID: ";
            cin >> bID;
            cin.ignore();

            cout << "Enter Budget Amount: ";
            cin >> startAmt;
            cin.ignore();

            cout << "Enter Start Date (YYYY-MM-DD): ";
            getline(cin, startD);

            cout << "Enter End Date (YYYY-MM-DD): ";
            getline(cin, endD);

            // For a new budget, remaining = startAmt
            Budget* b = new Budget(
                bID,
                acc.getAccountID(),
                startAmt,
                startAmt,
                startD,
                endD
            );
            budgets.addBudget(b);
            cout << "Budget created/updated.\n";
            budgets.saveBudgetsToFile("budgets.csv");

        }
        else if (ch == 2) {
            Budget* b = budgets.findByAccountID(acc.getAccountID());
            if (!b) {
                cout << "No budget set for this account.\n";
            } else {
                cout << "\n--- Budget for Account " << acc.getAccountID() << " ---\n";
                b->displayBudget();
            }
        }
        else if (ch == 3) {
            cout << "\n--- All Budgets ---\n";
            budgets.displayAllBudgets();
        }
        else if (ch == 4) {
            run = false;
        }
    }
}
