#include "user.h"

// Default Constructor
User::User() {
    UserId = 0; Name = ""; Email = ""; Password = ""; Currency = "";
    dob = date1(); failedAttempts = 0; locked = false;
}

// Parameterized Constructor
User::User(int id, string name, string email, string pass, string curr, date1 d) {
   setUserId(id); setName(name); setEmail(email);
   setPassword(pass); setCurrency(curr); setDOB(d);
   failedAttempts = 0; locked = false;
}

// --- SETTERS ---
void User::setUserId(int id) { UserId = id; }
void User::setName(string n) { Name = n; }
void User::setEmail(string e) { Email = e; }
void User::setPassword(string p) { Password = p; }
void User::setCurrency(string c) { Currency = c; }
void User::setDOB(const date1 d) { dob = d; }

// --- GETTERS ---
int User::getUserId() const { return UserId; }
string User::getName() const { return Name; }
string User::getEmail() const { return Email; }
string User::getPassword() const { return Password; }
string User::getCurrency() const { return Currency; }
date1 User::getDOB() const { return dob; }

// --- SECURITY LOCK SYSTEM ---
void User::incrementFailedAttempts() {
    failedAttempts++;
    if (failedAttempts >= 3)
        locked = true; // Lock the account on the 3rd fail
}

void User::resetFailedAttempts() { failedAttempts = 0; }
bool User::isLocked() { return locked; }

void User::unlock() {
    locked = false;
    failedAttempts = 0;
}