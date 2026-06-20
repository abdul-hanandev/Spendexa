#ifndef GOAL_STORAGE_H
#define GOAL_STORAGE_H

#include <string>
#include "Goal.h"
using namespace std;

// Independent utility functions for handling CSV operations
void saveGoalsToFile(const string& filename, Goal* goals[], int goalCount);
int loadGoalsFromFile(const string& filename, int userId, Goal* goals[], int maxGoals);

#endif