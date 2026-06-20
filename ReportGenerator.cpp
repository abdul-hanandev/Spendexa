#include "ReportGenerator.h"
#include <fstream>
#include <sstream>
#include <iostream>
using namespace std;

void ReportGenerator::exportUserReport(int userId, const string& outCsvFile) {
    // 1. Create the output file (e.g., "report_user_6.csv")
    ofstream out(outCsvFile);
    if (!out) {
        cout << "Cannot open report file: " << outCsvFile << "\n";
        return;
    }

    // 2. Set up our financial counters
    double totalIncome = 0, totalExpense = 0;
    double totalInvestmentsValue = 0;
    double totalLoanRemaining = 0;
    double totalBudgetStart = 0, totalBudgetRemaining = 0;

    // A giant string to hold all the individual rows of data before we print them
    string details;

    // ---------- TRANSACTIONS (Calculating Income & Expenses) ----------
    {
        // Open the persistent database file
        ifstream txIn("transactions.csv");
        string line;
        
        while (getline(txIn, line)) {
            if (line.empty()) continue; // Skip blank lines
            
            stringstream ss(line);
            string field;
            int txId, uid, ttype;
            float amount;
            string category, date;

            // Extract the comma-separated values
            getline(ss, field, ','); txId = stoi(field);
            getline(ss, field, ','); uid  = stoi(field);
            getline(ss, field, ','); amount = stof(field);
            getline(ss, field, ','); ttype  = stoi(field);
            getline(ss, category, ',');
            getline(ss, date);

            // SECURITY: If this row doesn't belong to the logged-in user, skip it!
            if (uid != userId) continue;

            // Math: Add to income or expense totals
            if (ttype == 0) totalIncome += amount;
            else totalExpense += amount;

            // Append this specific record to our "details" string for the bottom of the report
            details += "Transaction," + to_string(txId) + ","
                     + to_string(amount) + ","
                     + (ttype == 0 ? string("INCOME") : string("EXPENSE")) + ","
                     + category + ","
                     + date + ",\n";
        }
    }

    // ---------- INVESTMENTS ----------
    {
        ifstream invIn("investments.csv");
        string line;
        while (getline(invIn, line)) {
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

            // Add to total investment portfolio value
            totalInvestmentsValue += currentValue;

            string typeStr;
            switch (ttype) {
                case 0: typeStr = "PSX"; break;
                case 1: typeStr = "CRYPTO"; break;
                case 2: typeStr = "REAL_ESTATE"; break;
                default: typeStr = "METAL";
            }

            details += "Investment," + to_string(invId) + ","
                     + to_string(currentValue) + ","
                     + typeStr + ","
                     + assetName + ","
                     + date + ",Units=" + to_string(units) + "\n";
        }
    }

    // ---------- LOANS ----------
    {
        ifstream loanIn("loans.csv");
        string line;
        while (getline(loanIn, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string field;

            int loanId, uid;
            float loanAmount, interestRate, remainingAmount;
            string startDate, endDate;

            getline(ss, field, ','); loanId       = stoi(field);
            getline(ss, field, ','); uid          = stoi(field);
            getline(ss, field, ','); loanAmount   = stof(field);
            getline(ss, field, ','); interestRate = stof(field);
            getline(ss, startDate, ',');
            getline(ss, endDate,   ',');
            getline(ss, field);    remainingAmount = stof(field);

            if (uid != userId) continue;

            // Track how much debt the user currently holds
            totalLoanRemaining += remainingAmount;

            details += "Loan," + to_string(loanId) + ","
                     + to_string(remainingAmount) + ","
                     + "LOAN,"
                     + "Original=" + to_string(loanAmount) + " Rate=" + to_string(interestRate) + "%,"
                     + startDate + "-to-" + endDate + ",\n";
        }
    }

    // ---------- GOALS ----------
    {
        ifstream goalIn("goals.csv");
        string line;
        while (getline(goalIn, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string field;

            int goalId, uid;
            float targetAmount, currentAmount;
            string goalName, deadline;

            getline(ss, field, ','); goalId = stoi(field);
            getline(ss, field, ','); uid    = stoi(field);
            getline(ss, goalName, ',');
            getline(ss, field, ','); targetAmount  = stof(field);
            getline(ss, field, ','); currentAmount = stof(field);
            getline(ss, deadline);

            if (uid != userId) continue;

            // Goals don't directly add to net worth, so we just log them in the details
            details += "Goal," + to_string(goalId) + ","
                     + to_string(targetAmount) + ","
                     + "GOAL,"
                     + goalName + ","
                     + deadline + ",Current=" + to_string(currentAmount) + "\n";
        }
    }

    // ---------- BUDGETS ----------
    {
        ifstream budIn("budgets.csv");
        string line;
        while (getline(budIn, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string field;

            int budgetId, accountId, activeFlag;
            double startAmt, remAmt, spentAmt;
            string startD, endD;

            getline(ss, field, ','); budgetId  = stoi(field);
            getline(ss, field, ','); accountId = stoi(field);
            getline(ss, field, ','); startAmt  = stod(field);
            getline(ss, field, ','); remAmt    = stod(field);
            getline(ss, field, ','); spentAmt  = stod(field);
            getline(ss, startD, ',');
            getline(ss, endD,   ',');
            getline(ss, field);    activeFlag = stoi(field);

            if (accountId != userId) continue;

            totalBudgetStart     += startAmt;
            totalBudgetRemaining += remAmt;

            details += "Budget," + to_string(budgetId) + ","
                     + to_string(remAmt) + ","
                     + "BUDGET,"
                     + "Planned=" + to_string(startAmt) + ","
                     + startD + "-to-" + endD + ",Spent=" + to_string(spentAmt) + "\n";
        }
    }

    // ==========================================================
    // 3. FINAL FILE WRITING (The SUMMARY block + DETAILS block)
    // ==========================================================

    out << "SUMMARY\n";
    out << "Total Income," << totalIncome << "\n";
    out << "Total Expenses," << totalExpense << "\n";
    out << "Net Cash Flow," << (totalIncome - totalExpense) << "\n";
    out << "Current Investments Value," << totalInvestmentsValue << "\n";
    out << "Total Loan Remaining," << totalLoanRemaining << "\n";
    out << "Total Budget (Planned)," << totalBudgetStart << "\n";
    out << "Total Budget Remaining," << totalBudgetRemaining << "\n\n";

    // ----- DETAIL HEADER + ROWS -----
    out << "Section,Id,AmountOrValue,Type,CategoryOrName,Date,Extra\n";
    out << details;

    cout << ">>> Report generated to " << outCsvFile << " <<<\n" << endl;
}