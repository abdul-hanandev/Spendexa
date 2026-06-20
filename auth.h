#ifndef AUTH_H
#define AUTH_H

#include <string>
#include "user.h"
using namespace std;

// --- LINKED LIST NODE FOR COLLISION HANDLING ---
// Since two emails might hash to the same index, we use "Separate Chaining".
// Each index in the Hash Table holds a Linked List of Nodes.
class Node {
public:
    User data;
    Node* next;

    Node(const User& u) : data(u), next(nullptr) {}
};

class AuthManager {
private:
    int nextID; // Auto-increment ID for new users
    static const int SIZE = 1000; // The size of our Hash Table array
    
    Node* table[SIZE]; // The Hash Table (Array of Linked List Pointers)
    User* currentUser; // Tracks the currently logged-in user

    // The Hashing Algorithm
    int hashEmail(const string& email) const;

public:
    AuthManager();
    ~AuthManager(); // Destructor cleans up dynamic memory

    // Core Functions
    void registerUser(int, const string&, const string&, const string&, const string&, const date1&);
    User* findUserByEmail(const string&);
    bool login(const string&, const string&);
    
    // Security / Password Management
    bool changePassword(User*, const string&, const string&);
    bool resetPasswordWithDOB(User*, const date1&, const string&);
    
    // Session tracking
    void logout();
    User* getCurrentUser() const;

    // ID tracking
    int getNextID() const;
    void incrementID();
    
    // File I/O
    void saveAllUsersToFile(const string& filename);   
    void loadFromFile(const string& filename);
};

#endif