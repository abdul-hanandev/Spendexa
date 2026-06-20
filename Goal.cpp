#include "Goal.h"
#include "auth.h"
#include "user.h"
#include "Gstorage.h" // Needed to save changes immediately after modifying a goal

// Constructor using Member Initialization List
Goal::Goal(int goalId, int userId, const string& goalName,
    float targetAmount, float currentAmount, const string& deadline)
    : goalId(goalId), userId(userId), goalName(goalName),
    targetAmount(targetAmount), currentAmount(currentAmount),
    deadline(deadline) {}

// --- GETTERS ---
int Goal::getGoalId() const { return goalId; }
int Goal::getUserId() const { return userId; }
string Goal::getGoalName() const { return goalName; }
float Goal::getTargetAmount() const { return targetAmount; }
float Goal::getCurrentAmount() const { return currentAmount; }
string Goal::getDeadline() const { return deadline; }


// Safely updates the private variables with new data
void Goal::updateGoal(const string& newGoalName, float newTargetAmount,
    float newCurrentAmount, const string& newDeadline) {
    goalName = newGoalName;
    targetAmount = newTargetAmount;
    currentAmount = newCurrentAmount;
    deadline = newDeadline;
    cout << "Goal updated successfully!" << endl;
    displayGoalDetails();
}

// Confirms creation and shows the user their inputted data
void Goal::printCreationSuccess() const {
    cout << "\n>>> Goal Created Successfully! Please review your details: <<<\n";
    displayGoalDetails();
    cout << "--------------------------------------------------------\n";
}

// Calculates completion percentage to show on the dashboard
float Goal::getProgress() const {
    // Defensive check: Prevent dividing by zero if the target is set to 0
    if (targetAmount <= 0) return 0; 
    return (currentAmount / targetAmount) * 100;
}

void Goal::displayGoalDetails() const {
    cout << "Goal ID: " << goalId << " | Name: " << goalName 
         << " | Target: " << targetAmount << " | Current: " << currentAmount 
         << " | Progress: " << getProgress() << "% | Deadline: " << deadline << endl;
}

// ================= GOALS MENU (UI & LOGIC) =================

void goalsMenu(AuthManager& auth, User* u, Goal* goals[], int& goalCount, int MAX_GOALS) {
    bool goalsRunning = true;
    while (goalsRunning && auth.getCurrentUser()) {
        
        cout << "\n==== GOALS MENU ====\n";
        cout << "1. Add Goal\n";
        cout << "2. View All Goals\n";
        cout << "3. Update Goal Progress\n";
        cout << "4. Delete Goal\n";
        cout << "5. Back to Dashboard\n";
        cout << "Enter: ";

        int gch;
        cin >> gch;
        cin.ignore();

        if (gch == 1) { // ADD GOAL
            // BOUNDS CHECKING: Protects our static array from crashing the program
            if (goalCount >= MAX_GOALS) {
                cout << "Cannot add more goals. Storage full.\n";
                continue;
            }

            int goalId;
            string goalName;
            float targetAmount, currentAmount;
            string deadline;

            cout << "Enter Goal ID: ";
            cin >> goalId; cin.ignore();
            cout << "Enter Goal Name: ";
            getline(cin, goalName);
            cout << "Enter Target Amount: ";
            cin >> targetAmount; cin.ignore();
            cout << "Enter Current Amount: ";
            cin >> currentAmount; cin.ignore();
            cout << "Enter Deadline (YYYY-MM-DD): ";
            getline(cin, deadline);

            // Dynamically allocate a new Goal object
            goals[goalCount] = new Goal(
                goalId, u->getUserId(), goalName,
                targetAmount, currentAmount, deadline
            );
            
            // Display confirmation
            goals[goalCount]->printCreationSuccess();
            
            goalCount++;
            saveGoalsToFile("goals.csv", goals, goalCount);
        }
        else if (gch == 2) { // VIEW ALL
            if (goalCount == 0) {
                cout << "No goals added yet.\n";
                continue;
            }
            cout << "\n--- All Goals ---\n";
            for (int i = 0; i < goalCount; ++i) {
                cout << "\nGoal #" << (i + 1) << ":\n";
                goals[i]->displayGoalDetails();
            }
        }
        else if (gch == 3) { // UPDATE GOAL
            if (goalCount == 0) {
                cout << "No goals to update.\n";
                continue;
            }

            int gid;
            cout << "Enter Goal ID to update: ";
            cin >> gid;
            cin.ignore();

            Goal* g = nullptr;
            for (int i = 0; i < goalCount; ++i) {
                if (goals[i]->getGoalId() == gid) {
                    g = goals[i];
                    break;
                }
            }

            if (!g) {
                cout << "Goal not found.\n";
                continue;
            }

            string newName, newDeadline;
            float newTarget, newCurrent;

            cout << "Enter New Goal Name: ";
            getline(cin, newName);
            cout << "Enter New Target Amount: ";
            cin >> newTarget; cin.ignore();
            cout << "Enter New Current Amount: ";
            cin >> newCurrent; cin.ignore();
            cout << "Enter New Deadline (YYYY-MM-DD): ";
            getline(cin, newDeadline);

            g->updateGoal(newName, newTarget, newCurrent, newDeadline);
            saveGoalsToFile("goals.csv", goals, goalCount); // Re-save after updating!
        }
        else if (gch == 4) { // DELETE GOAL
            if (goalCount == 0) {
                cout << "No goals to delete.\n";
                continue;
            }

            int gid;
            cout << "Enter Goal ID to delete: ";
            cin >> gid;
            cin.ignore();

            int foundIndex = -1;
            // 1. Find the index of the goal in the array
            for (int i = 0; i < goalCount; ++i) {
                if (goals[i]->getGoalId() == gid) {
                    foundIndex = i;
                    break;
                }
            }

            if (foundIndex == -1) {
                cout << "Goal ID not found.\n";
            } else {
                // 2. Free the memory of the deleted object
                delete goals[foundIndex]; 

                // 3. Shift all remaining goals one step to the left to close the gap
                for (int i = foundIndex; i < goalCount - 1; ++i) {
                    goals[i] = goals[i + 1];
                }

                // 4. Clear the last pointer and reduce the count
                goals[goalCount - 1] = nullptr; 
                goalCount--;

                // 5. Update the CSV file to permanently remove it
                saveGoalsToFile("goals.csv", goals, goalCount);
                
                cout << ">>> Goal permanently deleted! <<<\n";
            }
        }
        else if (gch == 5) { // EXIT
            goalsRunning = false;
        }
    }
}