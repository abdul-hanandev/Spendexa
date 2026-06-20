#include "Loan.h"

// CONSTRUCTOR using a "Member Initialization List" (The stuff after the colon ':').
// This is highly efficient in C++ and automatically sets 'remainingAmount' 
// to equal the full 'loanAmount' the moment the object is created.
Loan::Loan(int loanId, int userId, float loanAmount,
    float interestRate, const string& startDate, const string& endDate)
    : loanId(loanId), userId(userId), loanAmount(loanAmount),
    interestRate(interestRate), startDate(startDate),
    endDate(endDate), remainingAmount(loanAmount) {} 

// --- GETTERS ---
int Loan::getLoanId() const { return loanId; }
int Loan::getUserId() const { return userId; }
float Loan::getLoanAmount() const { return loanAmount; }
float Loan::getInterestRate() const { return interestRate; }
string Loan::getStartDate() const { return startDate; }
string Loan::getEndDate() const { return endDate; }
float Loan::getRemainingAmount() const { return remainingAmount; }

// Simply prints a confirmation when a loan is generated in the menu.
void Loan::takeLoan() {
    cout << "Loan taken successfully!" << endl;
    getLoanDetails(); // Reusing our own method below to show the details
}

// --- BUSINESS LOGIC: Repaying the Loan ---
void Loan::repayLoan(float amount) {
    // Edge Case 1: User tries to pay a negative or zero amount
    if (amount <= 0) {
        cout << "Invalid repayment amount." << endl;
    }
    // Edge Case 2: User tries to pay MORE than they owe.
    // We shouldn't let the debt go into negative numbers, so we safely cap it at 0.
    else if (amount > remainingAmount) {
        remainingAmount = 0;
        cout << "Loan repaid in full." << endl;
    }
    // Standard Case: Deduct the payment from the remaining debt
    else {
        remainingAmount -= amount;
        cout << "Loan repayment successful." << endl;
    }
    
    // Show updated status after payment
    getLoanDetails();
}

// Utility method to display all loan data cleanly
void Loan::getLoanDetails() const {
    cout << "Loan ID: " << loanId << endl;
    cout << "User ID: " << userId << endl;
    cout << "Loan Amount: " << loanAmount << endl;
    cout << "Interest Rate: " << interestRate << "%" << endl; // Added a % sign here for better UI
    cout << "Start Date: " << startDate << endl;
    cout << "End Date: " << endDate << endl;
    cout << "Remaining Amount: " << remainingAmount << endl;
}