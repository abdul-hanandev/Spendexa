#ifndef BUDGET_H
#define BUDGET_H

#include <string>
#include <iostream>
using namespace std;

class Budget {
private:
    int budgetID;
    int linkedAccountID;
    double startAmount;
    double remainingAmount;
    double spentAmount;
    string startDate;
    string endDate;
    bool active;
    double alertThreshold;

public:
    Budget* next;

    Budget(int bID, int accID, double startAmt, double remAmt,
           string startD, string endD);

    int getAccountID();
  
    bool isWithinPeriod();
    bool canSpend(double amount);
    void deduct(double amount);
    bool isNearLimit();
    void displayBudget();
  
    // Functions for saving data in csv 
    int getBudgetId() const { return budgetID; }
    double getStartAmount() const { return startAmount; }
    double getRemainingAmount() const { return remainingAmount; }
    double getSpentAmount() const { return spentAmount; }
    string getStartDate() const { return startDate; }
    string getEndDate() const { return endDate; }
    bool isActive() const { return active; }


};

#endif
