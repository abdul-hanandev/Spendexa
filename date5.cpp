#include <iostream>
#include <string>
#include "date5.h"

using namespace std;

// Global arrays to easily map month numbers to names and days
int limit[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
string month[13] = {"", "JANUARY", "FEBRUARY", "MARCH", "APRIL", "MAY", "JUNE", 
                    "JULY", "AUGUST", "SEPTEMBER", "OCTOBER", "NOVEMBER", "DECEMBER"};

// Default constructor sets a placeholder date
date1::date1() {
    day = 1;
    mon = 1;
    year = 1000;
    setdate(day, mon, year);
}

// Parameterized constructor
date1::date1(int d, int m, int y) {
    setdate(d, m, y);
}

// --- OPERATOR OVERLOADING ---
// This tells C++ how to handle: cin >> myDate;
istream& operator>>(istream& in, date1& d) {
    cout << "Enter day: ";
    in >> d.day;
    cout << "Enter month: ";
    in >> d.mon;
    cout << "Enter year: ";
    in >> d.year;

    // Run the inputs through our validation setters
    d.setdate(d.day, d.mon, d.year);
    return in;
}

// This tells C++ how to handle: cout << myDate;
ostream& operator<< (ostream& out, date1& d) {
    out << d.getday() << " " << month[d.getmon()] << " " << d.getyear() << endl;
    return out;  
}

// --- ENCAPSULATION / VALIDATION LOGIC ---
void date1::setdate(int d, int m, int y) {
    setyear(y); // Set year first for leap year logic
    setmon(m);  // Then month
    setday(d);  // Then day, which depends on month and year
}

void date1::setyear(int y) {
    // Basic validation: ensure year is realistic
    year = (y >= 1900 && y <= 2025) ? y : 1900;
}

void date1::setmon(int m) {
    // Ensure month is between 1 and 12
    mon = (m >= 1 && m <= 12) ? m : 1;
}

void date1::setday(int d) {
    // 1. Check if the day is valid for the currently set month
    day = (d >= 1 && d <= limit[this->getmon()]) ? d : 1;
    
    // 2. Leap year check: If year is divisible by 4 AND it's February
    if (this->getyear() % 4 == 0 && this->getmon() == 2) {
        day = (d >= 1 && d <= 29) ? d : 1; // Allow 29 days
    }
}

// Simple getters
int date1::getday() const { return day; }
int date1::getmon() const { return mon; }
int date1::getyear() const { return year; }

// Helper to print out the date nicely formatted (e.g., 15 - MAY - 2024)
void date1::displaydate() { 
   cout << getday() << " - " << month[this->getmon()] << " - " << getyear() << endl;
}