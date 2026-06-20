#ifndef INVESTMENT_H
#define INVESTMENT_H

#include <iostream>
#include <string>
using namespace std;

class Investment {
public:
    // Different asset classes the user can invest in
    enum Type { PSX, CRYPTO, REAL_ESTATE, METAL };  // METAL = gold/silver

private:
    int investmentId;
    int userId;
    float amount;
    Type type;
    string assetName;   // e.g., "ENGRO", "BTC"
    string date;        // purchase date
    float units;        // optional: number of shares/coins/tolas
    float currentValue; // optional: latest market valuation

public:
    // Note: units and currentValue have default values (0.0f) if not provided
    Investment(int investmentId, int userId, float amount,
               Type type, const string& assetName,
               const string& date,
               float units = 0.0f,
               float currentValue = 0.0f);

    int getInvestmentId() const;
    int getUserId() const;
    float getAmount() const;
    Type getType() const;
    string getAssetName() const;
    string getDate() const;
    float getUnits() const;
    float getCurrentValue() const;

    void setCurrentValue(float value); // Useful for future market updates
    void displayInvestment() const;
};

#endif