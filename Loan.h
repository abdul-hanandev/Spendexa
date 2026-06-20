#ifndef LOAN_H
#define LOAN_H

#include <iostream>
#include <string>

using namespace std;

class Loan {
private:
    // ENCAPSULATION: We keep these private so external code cannot arbitrarily
    // change a user's loan balance or interest rate without using proper methods.
    int loanId;
    int userId;
    float loanAmount;
    float interestRate;
    string startDate;
    string endDate;
    float remainingAmount; // Tracks how much debt is left to pay

public:
    // Constructor: Initializes the loan when the user first takes it
    Loan(int loanId, int userId, float loanAmount,
        float interestRate, const string& startDate, const string& endDate);

    // Getters (Accessors) - marked 'const' because they only read data, never modify it
    int getLoanId() const;
    int getUserId() const;
    float getLoanAmount() const;
    float getInterestRate() const;
    string getStartDate() const;
    string getEndDate() const;
    float getRemainingAmount() const;

    // Business Logic Methods
    void takeLoan();              // Prints a status message when loan is created
    void repayLoan(float amount); // Safely deducts money from the debt
    void getLoanDetails() const;  // Prints all loan info to the console
};

#endif