// ============================================================
// File    : utils.cpp
// Project : Campus Smart Vending Machine (EEE123 Mini Project)
// Programmers: [Name 1], [Name 2], [Name 3], [Name 4]
// Purpose : Safe input reading, validation and money formatting
// ============================================================
#include <iostream>
#include <string>
#include <cstdlib>
#include "vending.h"
using namespace std;

// Programmers: [Name 1]
// Purpose: Remove leading and trailing spaces, tabs and \r from text
string trimText(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

// Programmers: [Name 1]
// Purpose: Read one whole line from the keyboard (safe against leftover
//          characters). Exits cleanly if the input stream is closed.
string readLine() {
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput closed. Exiting program.\n";
        exit(0);
    }
    return trimText(line);
}

// Programmers: [Name 1]
// Purpose: Convert text made only of digits (max 9) into an int
bool parseInt(const string& text, int& value) {
    if (text.empty() || text.size() > 9) return false;
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] < '0' || text[i] > '9') return false;
    }
    value = atoi(text.c_str());
    return true;
}

// Programmers: [Name 1]
// Purpose: Convert text like "3", "3.5" or "3.50" into cents.
//          Accepts at most 6 digits before and 2 digits after the dot.
bool parseMoney(const string& text, long& cents) {
    if (text.empty()) return false;
    size_t dot = text.find('.');
    string whole = (dot == string::npos) ? text : text.substr(0, dot);
    string frac  = (dot == string::npos) ? "" : text.substr(dot + 1);

    if (whole.empty() && frac.empty()) return false;
    if (whole.size() > 6 || frac.size() > 2) return false;
    if (dot != string::npos && frac.empty()) return false;   // "3." not allowed

    for (size_t i = 0; i < whole.size(); i++)
        if (whole[i] < '0' || whole[i] > '9') return false;
    for (size_t i = 0; i < frac.size(); i++)
        if (frac[i] < '0' || frac[i] > '9') return false;

    long wholePart = whole.empty() ? 0 : atol(whole.c_str());
    long fracPart  = 0;
    if (frac.size() == 1)      fracPart = (frac[0] - '0') * 10;
    else if (frac.size() == 2) fracPart = (frac[0] - '0') * 10 + (frac[1] - '0');

    cents = wholePart * 100 + fracPart;
    return true;
}

// Programmers: [Name 1]
// Purpose: Turn cents into text with 2 decimals (150 -> "1.50")
string formatMoney(long cents) {
    long whole = cents / 100;
    long frac  = cents % 100;
    string result = to_string(whole) + ".";
    if (frac < 10) result += "0";
    result += to_string(frac);
    return result;
}

// Programmers: [Name 1]
// Purpose: Ask repeatedly until the user enters a whole number in
//          the range [minVal, maxVal]
int getValidInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string line = readLine();
        int value = 0;
        if (!parseInt(line, value)) {
            cout << "  Invalid input. Please enter a whole number.\n";
        } else if (value < minVal || value > maxVal) {
            cout << "  Please enter a number from " << minVal
                 << " to " << maxVal << ".\n";
        } else {
            return value;
        }
    }
}

// Programmers: [Name 1]
// Purpose: Ask repeatedly until the user enters an amount of money
//          (e.g. 2 or 2.50) within [minCents, maxCents]; returns cents
long getValidMoney(const string& prompt, long minCents, long maxCents) {
    while (true) {
        cout << prompt;
        string line = readLine();
        long cents = 0;
        if (!parseMoney(line, cents)) {
            cout << "  Invalid amount. Example: 2 or 2.50\n";
        } else if (cents < minCents || cents > maxCents) {
            cout << "  Amount must be from RM " << formatMoney(minCents)
                 << " to RM " << formatMoney(maxCents) << ".\n";
        } else {
            return cents;
        }
    }
}
