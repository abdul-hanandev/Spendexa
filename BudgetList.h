#ifndef BUDGETLIST_H
#define BUDGETLIST_H

#include "Budget.h"

// Implements a Singly Linked List to dynamically store multiple Budget objects.
class BudgetList {
private:
    Budget* head; // Points to the very first budget in our list

public:
    BudgetList();

    void addBudget(Budget* b);
    Budget* findByAccountID(int accID);
    void displayAllBudgets();
    
    // File I/O Methods
    void saveBudgetsToFile(const string& filename) const;
    void loadBudgetsFromFile(const string& filename, int accountId);
};

#endif