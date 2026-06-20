#include "BudgetList.h"
#include <fstream>
#include <sstream>

// Constructor starts with an empty list
BudgetList::BudgetList() {
    head = nullptr;
}

// --- O(1) INSERTION AT HEAD ---
// Instead of traversing the whole list, we simply attach the new budget to the front.
// This makes adding a budget extremely fast: O(1) time complexity.
void BudgetList::addBudget(Budget* b) {
    b->next = head; // The new budget points to the old start of the list
    head = b;       // The head pointer is updated to the new budget
}

// --- O(n) LINEAR SEARCH ---
// We have to check each node one by one until we find the matching Account ID.
Budget* BudgetList::findByAccountID(int accID) {
    Budget* temp = head;
    while (temp) {
        if (temp->getAccountID() == accID)
            return temp;
        temp = temp->next; // Move to the next node
    }
    return nullptr; // Not found
}

// Traverses the linked list to display every item
void BudgetList::displayAllBudgets() {
    Budget* temp = head;
    while (temp) {
        temp->displayBudget();
        temp = temp->next;
    }
}

// --- SAVING DATA ---
void BudgetList::saveBudgetsToFile(const string& filename) const {
    ofstream out(filename, ios::app);  // Append mode
    if (!out) return;

    Budget* temp = head;
    while (temp) { // Traverse the linked list and write to CSV
        out << temp->getBudgetId() << ','
            << temp->getAccountID() << ','
            << temp->getStartAmount() << ','
            << temp->getRemainingAmount() << ','
            << temp->getSpentAmount() << ','
            << temp->getStartDate() << ','
            << temp->getEndDate() << ','
            << (temp->isActive() ? 1 : 0)
            << '\n';
        temp = temp->next;
    }
}

// --- LOADING DATA ---
void BudgetList::loadBudgetsFromFile(const string& filename, int accID) {
    ifstream in(filename);
    if (!in) return;

    // VERY IMPORTANT: Prevent Memory Leaks!
    // Before loading new data, we must clear the existing linked list from RAM.
    Budget* temp = head;
    while (temp) {
        Budget* nextNode = temp->next;
        delete temp; // Free the memory
        temp = nextNode;
    }
    head = nullptr;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string field;

        int bID, accountId, activeFlag;
        double startAmt, remAmt, spentAmt;
        string startD, endD;

        // Parse CSV string using commas as delimiters
        getline(ss, field, ','); bID       = stoi(field);
        getline(ss, field, ','); accountId = stoi(field);
        getline(ss, field, ','); startAmt  = stod(field);
        getline(ss, field, ','); remAmt    = stod(field);
        getline(ss, field, ','); spentAmt  = stod(field);
        getline(ss, startD, ',');
        getline(ss, endD,   ',');
        getline(ss, field);    activeFlag = stoi(field);

        if (accountId != accID) continue; // Only load budgets for the logged-in user

        Budget* b = new Budget(bID, accountId, startAmt, remAmt, startD, endD);
        addBudget(b); // Add the newly created object to our Linked List
    }
}