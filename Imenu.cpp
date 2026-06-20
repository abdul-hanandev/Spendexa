#include <iostream>
#include "Imenu.h"
#include "auth.h"
#include "Investment.h"
#include "user.h"
using namespace std;

void investmentMenu(AuthManager& auth, Account& acc) {
    User* u = auth.getCurrentUser();
    if (!u) return;

    bool run = true;
    while (run && auth.getCurrentUser()) {
        cout << "\n==== INVESTMENTS MENU ====\n";
        cout << "1. Add Investment\n";
        cout << "2. View All Investments\n";
        cout << "3. Back to Dashboard\n";
        cout << "Enter: ";
        int ch;
        cin >> ch;
        cin.ignore();

        if (ch == 1) {
            int id;
            float amount, units, currentValue;
            int typeChoice;
            string assetName, date;

            cout << "Enter Investment ID: ";
            cin >> id;
            cin.ignore();

            cout << "Select Type (1-PSX, 2-Crypto, 3-Real Estate, 4-Gold/Silver): ";
            cin >> typeChoice;
            cin.ignore();

            Investment::Type type;
            if (typeChoice == 1) type = Investment::PSX;
            else if (typeChoice == 2) type = Investment::CRYPTO;
            else if (typeChoice == 3) type = Investment::REAL_ESTATE;
            else type = Investment::METAL;

            cout << "Enter Asset Name: ";
            getline(cin, assetName);

            cout << "Enter Amount Invested: ";
            cin >> amount;
            cin.ignore();

            cout << "Enter Units (shares/coins/tolas, 0 if N/A): ";
            cin >> units;
            cin.ignore();

            cout << "Enter Purchase Date (YYYY-MM-DD): ";
            getline(cin, date);

            cout << "Enter Current Value (0 if unknown): ";
            cin >> currentValue;
            cin.ignore();

            Investment inv(
                id,
                u->getUserId(),
                amount,
                type,
                assetName,
                date,
                units,
                currentValue
            );

            acc.addInvestment(inv);   // use Account’s storage
            // Save toi CSV file
            acc.saveInvestmentsToFile("investments.csv");

        }
        else if (ch == 2) {
            acc.displayAllInvestments();   // show from Account
        }
        else if (ch == 3) {
            run = false;
        }
    }
}
