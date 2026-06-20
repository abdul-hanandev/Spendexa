#ifndef ACCOUNTBST_H
#define ACCOUNTBST_H

#include "Account.h"

// This class implements a Binary Search Tree (BST) to manage user accounts.
// It provides fast O(log n) time complexity for searching, which is much better
// than searching an array O(n) as the number of users grows.
class AccountBST {
private:
    Account* root; // The top (root) node of our tree

    // Private helper functions that use Recursion (which utilizes the system's Call Stack)
    Account* insertRec(Account* node, Account* acc);
    Account* searchRec(Account* node, int id);
    void inorder(Account* node);

public:
    AccountBST(); // Constructor

    // Public wrapper functions so the main program doesn't have to touch the 'root'
    void insert(Account* acc);
    Account* search(int id);
    void displayAll(); 
};

#endif
