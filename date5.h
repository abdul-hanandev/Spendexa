#ifndef DATE5_H
#define DATE5_H

#include <string>
#include <iostream>
using namespace std;

class date1 {
private:
    int day, mon, year; // Encapsulated date components

public:
    date1();  // Default constructor
    date1(int, int, int);  // Parameterized constructor
    
    // Setters (Mutators)
    void setdate(int, int, int);  
    void setday(int);
    void setmon(int);
    void setyear(int);
    
    // Getters (Accessors)
    int getday() const;
    int getmon() const;
    int getyear() const;
    
    // Display helper
    void displaydate();   

    // Operator Overloading: Allows us to use 'cin >>' and 'cout <<' directly on date1 objects!
    friend istream& operator >>(istream& in, date1& d);  
    friend ostream& operator <<(ostream& out, date1& d);  
};
#endif