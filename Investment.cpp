#include "Investment.h"

// Constructor
Investment::Investment(int investmentId, int userId, float amount,
                       Type type, const string& assetName,
                       const string& date, float units, float currentValue)
    : investmentId(investmentId), userId(userId), amount(amount),
      type(type), assetName(assetName), date(date),
      units(units), currentValue(currentValue) {}

// (Getters omitted for brevity, they are the same as before)

int Investment::getInvestmentId() const { return investmentId; }
int Investment::getUserId() const { return userId; }
float Investment::getAmount() const { return amount; }
Investment::Type Investment::getType() const { return type; }
string Investment::getAssetName() const { return assetName; }
string Investment::getDate() const { return date; }
float Investment::getUnits() const { return units; }
float Investment::getCurrentValue() const { return currentValue; }

void Investment::setCurrentValue(float value) { currentValue = value; }

// Formats the output depending on the Enum chosen
void Investment::displayInvestment() const {
    cout << "Investment ID: " << investmentId << endl;
    cout << "Asset: " << assetName << endl;
    cout << "Category: ";
    // Switch case to print the correct Enum string
    switch (type) {
        case PSX:         cout << "PSX"; break;
        case CRYPTO:      cout << "Crypto"; break;
        case REAL_ESTATE: cout << "Real Estate"; break;
        case METAL:       cout << "Gold/Silver"; break;
    }
    cout << endl;
    cout << "Amount Invested: " << amount << endl;
    if (units > 0) cout << "Units: " << units << endl; // Only show if applicable
    cout << "Date: " << date << endl;
    if (currentValue > 0) cout << "Current Value: " << currentValue << endl;
}