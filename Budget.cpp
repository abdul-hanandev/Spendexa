#include "Budget.h"
#include "utils.h"

Budget::Budget(int bID, int accID, double startAmt, double remAmt,
               string startD, string endD) {
    budgetID = bID;
    linkedAccountID = accID;
    startAmount = startAmt;
    remainingAmount = remAmt;
    spentAmount = startAmt - remAmt;
    startDate = startD;
    endDate = endD;
    active = true;
    alertThreshold = 0.8;
    next = nullptr;
}

int Budget::getAccountID() {
    return linkedAccountID;
}

bool Budget::isWithinPeriod() {
    string today = getCurrentDate();
    return today >= startDate && today <= endDate;
}

bool Budget::canSpend(double amount) {
    return active && remainingAmount >= amount && isWithinPeriod();
}

void Budget::deduct(double amount) {
    if (canSpend(amount)) {
        remainingAmount -= amount;
        spentAmount += amount;
    }
}

bool Budget::isNearLimit() {
    return remainingAmount <= startAmount * (1 - alertThreshold);
}

void Budget::displayBudget() {
    cout << "Budget ID: " << budgetID
         << " | Account ID: " << linkedAccountID
         << " | Remaining: " << remainingAmount
         << " | Spent: " << spentAmount
         << " | Active: " << (active ? "Yes" : "No") << endl;
}
