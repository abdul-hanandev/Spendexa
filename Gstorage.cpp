#include "Gstorage.h"
#include <fstream>
#include <sstream>
using namespace std;

// --- SAVING DATA ---
void saveGoalsToFile(const string& filename, Goal* goals[], int goalCount) {
    // ios::trunc means it completely overwrites the existing file with the fresh array data
    ofstream out(filename, ios::trunc);    
    if (!out) return; // Fail safely if file cannot be opened

    for (int i = 0; i < goalCount; ++i) {
        Goal* g = goals[i];
        // Write each attribute separated by a comma
        out << g->getGoalId() << ','
            << g->getUserId() << ','
            << g->getGoalName() << ','
            << g->getTargetAmount() << ','
            << g->getCurrentAmount() << ','
            << g->getDeadline()
            << '\n';
    }
}

// --- LOADING DATA ---
int loadGoalsFromFile(const string& filename, int userId, Goal* goals[], int maxGoals) {
    ifstream in(filename);
    if (!in) return 0; // Return 0 goals loaded if file doesn't exist yet (e.g., first run)

    string line;
    int count = 0;
    
    // Read the file line-by-line. Also ensure we don't exceed max array limits!
    while (getline(in, line) && count < maxGoals) {
        if (line.empty()) continue; // Skip blank lines

        // A stringstream allows us to parse the comma-separated string easily
        stringstream ss(line);
        string field;

        int goalId, uid;
        float targetAmount, currentAmount;
        string goalName, deadline;

        // Extract data up to the next comma, convert string to int/float if necessary
        getline(ss, field, ','); goalId = stoi(field);
        getline(ss, field, ','); uid    = stoi(field);
        getline(ss, goalName, ',');
        getline(ss, field, ','); targetAmount  = stof(field);
        getline(ss, field, ','); currentAmount = stof(field);
        getline(ss, deadline); // The last item doesn't end with a comma

        // IMPORTANT: Only load goals that belong to the currently logged-in user!
        if (uid != userId) continue;

        // Reconstruct the C++ object from the raw file data
        goals[count] = new Goal(goalId, uid, goalName, targetAmount, currentAmount, deadline);
        ++count;
    }
    
    // Return how many goals were successfully loaded into the array
    return count;
}