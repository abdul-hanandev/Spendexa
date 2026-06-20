#ifndef GOAL_H
#define GOAL_H

#include <iostream>
#include <string>
using namespace std;

class Goal {
private:
    // ENCAPSULATION: Keeping the core metrics private.
    int goalId;
    int userId;
    string goalName;
    float targetAmount;   // How much money you want to save
    float currentAmount;  // How much you have saved so far
    string deadline;      // The target date

public:
    // Constructor
    Goal(int goalId, int userId, const string& goalName,
         float targetAmount, float currentAmount, const string& deadline);

    // Getters (Accessors) - 'const' because they don't change object data
    int getGoalId() const;
    int getUserId() const;
    string getGoalName() const;
    float getTargetAmount() const;
    float getCurrentAmount() const;
    string getDeadline() const;

    // Mutator: Allows the user to edit an existing goal
    void updateGoal(const string& newGoalName, float newTargetAmount,
                    float newCurrentAmount, const string& newDeadline);
    
    // UI Helpers
    void printCreationSuccess() const; 
    void displayGoalDetails() const;
    
    // Business Logic: Calculates percentage of completion
    float getProgress() const;
};

// ===== MENU HELPER (Outside the class) =====
// Forward declarations tell the compiler these classes exist, 
// so we don't have to #include their massive headers here.
class AuthManager;  
class User;

void goalsMenu(AuthManager& auth, User* u, Goal* goals[], int& goalCount, int MAX_GOALS);

#endif