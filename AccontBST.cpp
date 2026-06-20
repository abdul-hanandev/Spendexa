#include "AccontBST.h"

// Default Constructor: The tree starts empty
AccountBST::AccountBST() {
    root = nullptr;
}

// --- RECURSIVE INSERTION ---
// This function traverses down the tree to find the correct empty spot for a new account.
Account* AccountBST::insertRec(Account* node, Account* acc) {
    // Base Case: We found an empty spot!
    if (!node) 
        return acc;

    // If the new ID is smaller, go to the Left Child
    if (acc->getAccountID() < node->getAccountID())
        node->leftChild = insertRec(node->leftChild, acc);
    // If the new ID is larger, go to the Right Child
    else
        node->rightChild = insertRec(node->rightChild, acc);
        
    return node;
}

// Public wrapper for insertion
void AccountBST::insert(Account* acc) {
    root = insertRec(root, acc);
}

// --- RECURSIVE SEARCH ---
Account* AccountBST::searchRec(Account* node, int id) {
    // Base Cases: We hit a dead end (nullptr) OR we found the exact account
    if (!node || node->getAccountID() == id) 
        return node;
        
    // If the target ID is smaller than the current node's ID, search the left subtree
    if (id < node->getAccountID())
        return searchRec(node->leftChild, id);
        
    // Otherwise, search the right subtree
    return searchRec(node->rightChild, id);
}

// Public wrapper for searching
Account* AccountBST::search(int id) {
    return searchRec(root, id);
}

// --- TREE TRAVERSAL ---
// In-Order Traversal visits: Left Node -> Root -> Right Node
// This naturally prints out the accounts sorted in ascending order by ID!
void AccountBST::inorder(Account* node) {
    if (!node) return; // Base case: end of branch
    
    inorder(node->leftChild);
    node->displayAccount();
    inorder(node->rightChild);
}

// Public wrapper to print all accounts
void AccountBST::displayAll() {
    inorder(root);
}