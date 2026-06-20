#include <iostream>
#include "Lmenu.h"
#include "user.h"
using namespace std;

void loanMenu(AuthManager& auth, Account& acc) {
    User* u = auth.getCurrentUser();
    if (!u) return;

    bool run = true;
    while (run && auth.getCurrentUser()) {
        cout << "\n==== LOANS MENU ====\n";
        cout << "1. Take New Loan\n";
        cout << "2. View All Loans\n";
        cout << "3. Repay Loan\n";
        cout << "4. Back to Dashboard\n";
        cout << "Enter: ";
        int ch;
        cin >> ch;
        cin.ignore();

        if (ch == 1) {
            int id;
            float amount, rate;
            string startDate, endDate;

            cout << "Enter Loan ID: ";
            cin >> id;
            cin.ignore();

            cout << "Enter Loan Amount: ";
            cin >> amount;
            cin.ignore();

            cout << "Enter Interest Rate (e.g. 5.5): ";
            cin >> rate;
            cin.ignore();

            cout << "Enter Start Date (YYYY-MM-DD): ";
            getline(cin, startDate);

            cout << "Enter End Date (YYYY-MM-DD): ";
            getline(cin, endDate);

            Loan loan(id, u->getUserId(), amount, rate, startDate, endDate);
            loan.takeLoan();
            acc.addLoan(loan);
            acc.saveLoansToFile("loans.csv");

        }
        else if (ch == 2) {
            acc.displayAllLoans();
        }
        else if (ch == 3) {
            int id;
            float pay;
            cout << "Enter Loan ID to repay: ";
            cin >> id;
            cin.ignore();

            Loan* l = acc.searchLoanById(id);
            if (!l) {
                cout << "Loan not found.\n";
                continue;
            }

            cout << "Enter repayment amount: ";
            cin >> pay;
            cin.ignore();

            l->repayLoan(pay);
            // Optionally also record this as a Transaction::EXPENSE here.
        }
        else if (ch == 4) {
            run = false;
        }
    }
}
