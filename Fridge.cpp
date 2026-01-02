/**
 * Fridge.cpp
 *
 * Description: Implementation of the Fridge class. Includes logic for
 * date parsing and inventory management.
 */

#include "Fridge.h"
#include <iostream>
#include <ctime>
#include <sstream>
#include <cmath>

// Helper: Parse YYYY-MM-DD to time_t (seconds)
// We use a simple parsing strategy using sscanf/tm struct.
long Fridge::parseDate(string dateStr) const {
    struct tm tm = {0};
    int year, month, day;

    // Parse the string
    if (sscanf(dateStr.c_str(), "%d-%d-%d", &year, &month, &day) != 3) {
        return -1; // Error parsing
    }

    tm.tm_year = year - 1900; // Years since 1900
    tm.tm_mon = month - 1;    // Months 0-11
    tm.tm_mday = day;

    return mktime(&tm); // Convert to time_t
}

// Strict Date Validation Logic
bool Fridge::isValidDate(string dateStr) {
    // 1. Check Length (must be 10: YYYY-MM-DD)
    if (dateStr.length() != 10) return false;

    // 2. Check Format (hyphens at index 4 and 7)
    if (dateStr[4] != '-' || dateStr[7] != '-') return false;

    // 3. Parse Integers
    try {
        int year = stoi(dateStr.substr(0, 4));
        int month = stoi(dateStr.substr(5, 2));
        int day = stoi(dateStr.substr(8, 2));

        // 4. Basic Range Checks
        if (year < 1900 || year > 2100) return false; // Reasonable year limits
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > 31) return false;

        // 5. Days in Month Check
        int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

        // Handle Leap Years:
        // A year is a leap year if divisible by 4, unless divisible by 100 but not 400.
        if (month == 2) {
            bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            if (isLeap) daysInMonth[2] = 29;
        }

        if (day > daysInMonth[month]) return false;

        return true;
    } catch (...) {
        // If stoi fails (e.g. user entered "2025-XX-YY"), return false
        return false;
    }
}

// Adds a new item to the inventory vector
void Fridge::addItem(const Item& item) {
    inventory.push_back(item);
    cout << "Item added successfully." << endl;
}

// Iterates through the vector and calls the display method of each item [cite: 45]
void Fridge::viewInventory() const {
    cout << "\n=== Current Fridge Inventory ===" << endl;
    if (inventory.empty()) {
        cout << "The fridge is empty." << endl;
        return;
    }

    for (const auto& item : inventory) {
        item.display();
    }
    cout << "================================" << endl;
}

// Logic to check expiration dates against the current date
void Fridge::checkExpiringItems(string currentDate) const {
    cout << "\n=== Items Expiring Within 3 Days (relative to " << currentDate << ") ===" << endl;

    long currentObj = parseDate(currentDate);
    if (currentObj == -1) {
        cout << "Error: Invalid current date format. Please use YYYY-MM-DD." << endl;
        return;
    }

    bool found = false;
    // Define seconds in a day
    const double SECONDS_IN_DAY = 60 * 60 * 24;

    for (const auto& item : inventory) {
        long expiryObj = parseDate(item.getExpiryDate());

        if (expiryObj != -1) {
            double diffSeconds = difftime(expiryObj, currentObj);
            double diffDays = diffSeconds / SECONDS_IN_DAY;

            // Check if expired or expiring within 3 days (0 <= days <= 3)
            // Note: We also show items strictly expired (negative days) if desired,
            // but the prompt specifically asks for "expiring within 3 days".
            // We interpret this as "upcoming expiry" (0 to 3 days) or "Already Expired".

            if (diffDays >= 0 && diffDays <= 3) {
                cout << "[WARNING] ";
                item.display();
                found = true;
            } else if (diffDays < 0) {
                 cout << "[EXPIRED] ";
                 item.display();
                 found = true;
            }
        }
    }

    if (!found) {
        cout << "No items are expiring within the next 3 days." << endl;
    }
}

// Groups items by category using a Map data structure [cite: 47]
void Fridge::groupItemsByCategory() const {
    cout << "\n=== Inventory by Category ===" << endl;
    if (inventory.empty()) {
        cout << "The fridge is empty." << endl;
        return;
    }

    // Map stores Key: Category Name, Value: List of Items
    map<string, vector<Item> > categoryMap;

    for (const auto& item : inventory) {
        categoryMap[item.getCategory()].push_back(item);
    }

    // Iterate through the map to display
    for (const auto& entry : categoryMap) {
        cout << "\nCategory: " << entry.first << endl;
        for (const auto& item : entry.second) {
            cout << "  "; // Indent
            item.display();
        }
    }
}

// Helper to check if item exists
bool Fridge::hasItem(const string& checkName) const {
    for (const auto& item : inventory) {
        // Compare names (simplified check)
        if (item.getName() == checkName) {
            return true;
        }
    }
    return false;
}
