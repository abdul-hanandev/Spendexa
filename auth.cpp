#include "auth.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

AuthManager::AuthManager() { 
    currentUser = nullptr; // No one is logged in at start

    // Initialize all buckets in the hash table to NULL
    for (int i = 0; i < SIZE; i++) {
        table[i] = nullptr;
    }

    nextID = 1;
    loadFromFile("users.csv"); // Load persistent data
}

// DESTRUCTOR: Prevents Memory Leaks when program closes
AuthManager::~AuthManager() {
    for (int i = 0; i < SIZE; i++) {
        Node* current = table[i];
        // Delete every linked list node in this bucket
        while (current != nullptr) {
            Node* temp = current;   
            current = current->next; 
            delete temp; 
        }
        table[i] = nullptr; 
    }
}

// --- DSA ALGORITHM: DJB2 HASH FUNCTION ---
// This converts a string (Email) into a unique integer index (0 to 999).
// O(L) time complexity, where L is the length of the email string.
int AuthManager::hashEmail(const string& email) const {
    unsigned long h = 5381;
    for (char c : email)
        h = ((h << 5) + h) + c; // bitwise shift logic
    return h % SIZE; // modulo ensures index fits in our array bounds
}

// Helper function to validate password strength
bool isValidPassword(const string& p) {
    if (p.length() < 6) return false;
    bool letter = false, digit = false;
    for (char c : p) {
        if (isalpha(c)) letter = true;
        if (isdigit(c)) digit = true;
    }
    return letter && digit;
}

// O(1) Insertion (Average Case)
void AuthManager::registerUser(int id, const string& name, const string& email, 
                               const string& password, const string& currency, const date1& dob) {
    if (findUserByEmail(email)) {
        cout << "User already exists.\n";
        return;
    }
    if (!isValidPassword(password)) {
        cout << "Weak password. Must be 6+ chars with letters and numbers.\n";
        return;
    }

    User u(id, name, email, password, currency, dob);
    int index = hashEmail(email);
    
    // Separate Chaining: Insert new node at the HEAD of the linked list for this bucket
    Node* n = new Node(u);
    n->next = table[index];
    table[index] = n;
}

// O(1) Search (Average Case)
User* AuthManager::findUserByEmail(const string& email) {
    int index = hashEmail(email); // Jump instantly to the correct bucket
    Node* node = table[index];

    // Traverse the linked list (chain) in case of collisions
    while (node) {
        if (node->data.getEmail() == email)
            return &node->data; // Found!
        node = node->next;
    }
    return nullptr; // Not found
}

bool AuthManager::login(const string& email, const string& password) {   
    User* user = findUserByEmail(email);
    if (!user) {
        cout << "User not found.\n";
        return false;
    }
    if (user->isLocked()) {
        return false;
    }
    if (user->getPassword() == password) {
        user->resetFailedAttempts(); // Successful login resets the counter
        currentUser = user; // Set active session
        return true;
    }

    user->incrementFailedAttempts(); // Penalize wrong password
    return false;
}

// ... (changePassword and resetPasswordWithDOB remain the same) ...
bool AuthManager::changePassword(User* user, const string& oldPass, const string& newPass) {
    if (!user) return false;
    if (user->getPassword() != oldPass) {
        cout << "Old password incorrect.\n";
        return false;
    }
    if (!isValidPassword(newPass)) {
        cout << "Weak password.\n";
        return false;
    }
    user->setPassword(newPass);
    return true;
}

bool AuthManager::resetPasswordWithDOB(User* user, const date1& inputdob, const string& newPass) {
    if (!user) return false;
    if (user->getDOB().getday() != inputdob.getday() ||
        user->getDOB().getmon() != inputdob.getmon() ||
        user->getDOB().getyear() != inputdob.getyear())
        return false;

    user->setPassword(newPass);
    user->unlock(); // Restore access to the locked account
    return true;
}

void AuthManager::logout() { currentUser = nullptr; }
User* AuthManager::getCurrentUser() const { return currentUser; }
int AuthManager::getNextID() const { return nextID; }
void AuthManager::incrementID() { nextID++; }

// --- FILE I/O ---
void AuthManager::saveAllUsersToFile(const string& filename) {
    ofstream f(filename, ios::trunc); // Clear current file and overwrite
    if (!f) return;

    // We must loop through the entire hash table array AND every linked list chain
    for (int i = 0; i < SIZE; i++) {
        Node* curr = table[i];
        while (curr) {
            const User& u = curr->data;
            const date1& dob = u.getDOB();

            f << u.getUserId() << ',' << u.getName() << ',' << u.getEmail() << ','
              << u.getPassword() << ',' << u.getCurrency() << ','
              << dob.getday() << ',' << dob.getmon() << ',' << dob.getyear() << '\n';

            curr = curr->next;
        }
    }
    f.close();
}

void AuthManager::loadFromFile(const string& file) {
    ifstream f(file);
    if (!f) return;

    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string field;
        int id, dd, mm, yy;
        string name, email, pass, curr;

        getline(ss, field, ','); id = stoi(field);
        getline(ss, name,  ',');
        getline(ss, email, ',');
        getline(ss, pass,  ',');
        getline(ss, curr,  ',');
        getline(ss, field, ','); dd = stoi(field);
        getline(ss, field, ','); mm = stoi(field);
        getline(ss, field);      yy = stoi(field);

        date1 d(dd, mm, yy);
        User u(id, name, email, pass, curr, d);

        // Manually place the loaded user directly into the hash table
        int index = hashEmail(email);
        Node* n = new Node(u);
        n->next = table[index];
        table[index] = n;

        if (id >= nextID) nextID = id + 1; // Keep the auto-increment ID accurate
    }
    f.close();
}