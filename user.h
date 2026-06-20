#ifndef USER_H
#define USER_H

#include <string>
#include "date5.h" // Custom Date class
using namespace std;

class User {
private:
    int UserId;      // Auto-incremented unique ID
    string Name;
    string Email;    // This acts as our Hash Table KEY
    string Password;     
    string Currency;
    date1 dob;

    // Security Features
    int failedAttempts; // Tracks wrong password entries
    bool locked;        // Locks account after 3 fails

public:
    User(); // Default
    User(int id, string name, string email, string pass, string curr, date1 d);

    // Setters
    void setUserId(int);
    void setName(string);
    void setEmail(string);
    void setPassword(string);
    void setCurrency(string);
    void setDOB(const date1);

    // Getters
    int getUserId() const;
    string getName() const;
    string getEmail() const;
    string getPassword() const;
    string getCurrency() const;
    date1 getDOB() const;

    // Locking System Logic
    void incrementFailedAttempts();
    void resetFailedAttempts();
    bool isLocked();
    void unlock();
};

#endif