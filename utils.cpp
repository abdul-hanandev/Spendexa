#include "utils.h"
#include <ctime>
#include <cstdio>
#include <iostream>

using namespace std;

// This function grabs the live date from the computer's clock.
string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now); // Convert raw time to a readable structure

    // tm_year is years since 1900, so we add 1900.
    int year = 1900 + ltm->tm_year;
    // tm_mon is 0-indexed (Jan is 0), so we add 1.
    int month = 1 + ltm->tm_mon;
    int day = ltm->tm_mday;

    // Format the date as "YYYY-MM-DD" safely using sprintf
    char dateStr[11];
    sprintf(dateStr, "%04d-%02d-%02d", year, month, day);

    return string(dateStr);
}

// A simple reusable header to keep the terminal looking professional
void showAppTitle() {
    cout << "=====================================\n";
    cout << "=          Spendexa                 =\n" ;
    cout << "=====================================\n\n";
}

// Clears the terminal screen to make menus readable (Windows specific)
void clearScreen() {
    system("cls");  
}