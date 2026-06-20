#include <iostream>
#include "auth.h"
#include "Account.h"
#include "Fmenu.h"
#include "Transaction.h"
#include "goal.h"
#include "Investment.h"
#include "Imenu.h"
#include "Loan.h"
#include "Lmenu.h"
#include "Budget.h"
#include "BudgetList.h"
#include "Bmenu.h"
#include "Gstorage.h"
#include "ReportGenerator.h"
#include "utils.h"

using namespace std;

void showDashboard(User* u)
{
    cout << "\n===== USER DASHBOARD =====\n";
    cout << "ID       : " << u->getUserId() << endl;
    cout << "Name     : " << u->getName() << endl;
    cout << "Email    : " << u->getEmail() << endl;
    cout << "Currency : " << u->getCurrency() << endl;

    cout << "DOB      : ";
    u->getDOB().displaydate();
    cout << "\n=========================\n";
}

int main()
{
    AuthManager auth;
    // auth.loadFromFile("users.txt");

    while (true)
    {   
        showAppTitle(); 
        cout << "\n===== SYSTEM MENU =====\n";
        cout << "1. Login\n";
        cout << "2. Create Account\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        int ch;
        cin >> ch;
        cin.ignore();
        clearScreen();

        // -------------- EXIT -------------------
        if (ch == 3)   
        {
            cout << "System shutting down...\n";
            break;
        }

        // --------------- CREATE ACCOUNT -----------------
        
        if (ch == 2)
        {
            string name, email, pass, curr;
            date1 dob;

            cout << "\n===== CREATE ACCOUNT =====\n";

            cout << "\nGenerated ID: " << auth.getNextID() << endl;
            int id = auth.getNextID();
            auth.incrementID();

            cout << "Enter Name: ";
            getline(cin, name);

            cout << "Enter Email: ";
            getline(cin, email);

            cout << "Enter Password: ";
            getline(cin, pass);

            cout << "Enter Currency: ";
            getline(cin, curr);

            cout << " ------ Enter DOB ------ \n";
            cin >> dob;
            cin.ignore();      //to work correctly with string inputs

            auth.registerUser(id, name, email, pass, curr, dob);
            auth.saveAllUsersToFile("users.csv");

            cout << "------- Account created! successfully! -------\n";
        }
    
        // ------------- LOGIN ------------
else if (ch == 1)
{
    showAppTitle();
    string email, pass;
    cout << "Enter your Email: ";
    getline(cin, email);
  

    User* u = auth.findUserByEmail(email);
    if (!u)
    {
        cout << "User not found.\n";
        continue;
    }

    int attempts = 0;
    bool loginSuccess = false;

    while (attempts < 3)
    {
        cout << "Enter your Password: ";
        getline(cin, pass);

        if (auth.login(email, pass))
        {
            loginSuccess = true;
            break;
        }

        attempts++;
        cout << "Wrong! Attempts left: " << (3 - attempts) << "\n";
    }

    // If login failed or account is locked, handle this branch
    if (!loginSuccess)
    {
        if (u->isLocked())
        {
            cout << "Account locked!\n";
            cout << "Forgot password? (y/n): ";

            char op;
            cin >> op;
            cin.ignore();

            if (op == 'y' || op == 'Y')
            {
                date1 d;
                cout << "Enter DOB to recover:\n ";
                cin >> d;
                cin.ignore();

                cout << "Enter New Password: ";
                getline(cin, pass);

                if (auth.resetPasswordWithDOB(u, d, pass))
                {
                    cout << "Password Reset!\n";
                    auth.saveAllUsersToFile("users.csv");
                }
                else
                    cout << "DOB mismatch!  Recovery failed\n";
            }
        }
        continue; // back to main menu
    }

    // ====== LOGIN SUCCESS: set u to current user and create Account ======
    clearScreen();
    showAppTitle();
    cout << "-------- Login Successful --------\n\n";
    u = auth.getCurrentUser();
    Account userAccount(u->getUserId(), u->getName(), 0.0, 0.0);
    userAccount.loadTransactionsFromFile("transactions.csv", u->getUserId());
    userAccount.loadInvestmentsFromFile("investments.csv", u->getUserId());
    userAccount.loadLoansFromFile("loans.csv", u->getUserId());

    // simple goal storage for this user
    const int MAX_GOALS = 10;
    Goal* goals[MAX_GOALS];
    int goalCount = 0;
    for (int i = 0; i < MAX_GOALS; ++i) goals[i] = nullptr;
    // Load for csv
    goalCount = loadGoalsFromFile("goals.csv", u->getUserId(), goals, MAX_GOALS);

  
    // For Investment 
    const int MAX_INVESTMENTS = 20;
    Investment* investments[MAX_INVESTMENTS];
    int invCount = 0;
    for (int i = 0; i < MAX_INVESTMENTS; ++i) investments[i] = nullptr;

    // Budget list
    BudgetList budgets;
    budgets.loadBudgetsFromFile("budgets.csv", userAccount.getAccountID());

    // ====================== DASHBOARD LOOP =======================
    while (auth.getCurrentUser())
    {
    User* u = auth.getCurrentUser();   // add this line
    clearScreen();   
    showAppTitle();
    showDashboard(u);

    cout << "\n===== DASHBOARD =====\n";
    cout << "User: "        << u->getName()
     << " | Cash: "      << userAccount.getBalance()
     << " | Net Worth: " << userAccount.calculateNetWorth()
     << " | Goals: "     << goalCount
     << endl;
     
    Budget* b = budgets.findByAccountID(userAccount.getAccountID());
    if (b) {
    cout << " | Budget Remaining: " << b->getRemainingAmount();  // add getter if needed
    }
    cout << endl;


cout << "\n1. Refresh Dashboard\n"
     << "2. Change Password\n"
     << "3. Open Finance Menu\n"
     << "4. Goals Menu\n"
     << "5. Investment Menu\n"
     << "6. Loan Menu\n"
     << "7. Budget Menu\n"
     << "8. Generate Report\n"
     << "9. Logout\n"
     << "10. Exit System\n"
     << "Enter: ";

        int op;
        cin >> op;
        cin.ignore();

        if (op == 1) continue;   // refresh

        if (op == 2)
        {
            string oldP, newP;
            cout << "Enter your Old Password: ";
            getline(cin, oldP);

            cout << "Enter New Password: ";
            getline(cin, newP);

            if (auth.changePassword(auth.getCurrentUser(), oldP, newP))
            {
                cout << "Password Updated!\n";
                auth.saveAllUsersToFile("users.txt");
            }
            else
                cout << "Password change failed.\n";
        }
        else if (op == 3)
        {
         clearScreen();   
        showAppTitle(); 
        financeMenu(auth, u, userAccount, budgets);
        }
        else if (op == 4)
        {
            clearScreen();   
            showAppTitle();
            goalsMenu(auth, u, goals, goalCount, MAX_GOALS);
         }

        else if (op == 5)
        {
         clearScreen();   
         showAppTitle();
      investmentMenu(auth, userAccount);
    }   
        else if (op == 6) {
      clearScreen();   
      showAppTitle();
        loanMenu(auth, userAccount);
    }

    else if (op == 7) {
      clearScreen();   
      showAppTitle();
    budgetMenu(auth, userAccount, budgets);
    }
 
    else if (op == 8) {
    int uid = u->getUserId();
    string filename = "report_user_" + to_string(uid) + ".csv";
    ReportGenerator::exportUserReport(uid, filename);
}
        else if (op == 9)
        {
          auth.logout();
          clearScreen();   
            cout << "Logged out.\n";
        }
        else if (op == 10)
        {
            auth.logout();
           clearScreen();   
            cout << "System shutting down...\n";
            return 0;
        }
    }
}
    }

    return 0;
}

