/**
 * File: main.cpp
 * Description: Main driver program for the Smart Fridge Inventory Manager.
 * Features:
 * - Strict Input Validation (Prevents buffer overflows from 1.0, 1/0, etc.)
 * - Duplicate "Soft Warnings"
 * - Input Trimming (Handles accidental spaces)
 */

#include <iostream>
#include <limits>
#include <algorithm> // For checking string content
#include <string>    // For stoi
#include "Fridge.h"
#include "Item.h"

using namespace std;

// --- HELPER FUNCTIONS ---

/**
 * Function: trim
 * Description: Removes leading and trailing whitespace.
 * Fixes issues where "Banana " is treated differently from "Banana".
 */
string trim(const string& str) {
    size_t first = str.find_first_not_of(' ');
    if (string::npos == first) return str;
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

/**
 * Function: isValidName
 * Description: Checks if string has at least one LETTER.
 * Rejects "123", "@@@", or empty strings.
 */
bool isValidName(const string& str) {
    if (str.length() < 1) return false;
    for (char c : str) {
        if (isalpha(c)) return true; // Must contain at least one letter
    }
    return false;
}

/**
 * Function: isInteger
 * Description: Checks if a string contains ONLY digits.
 * Used to validate menu selection (rejects 1.0, 1/0, 1 2).
 */
bool isInteger(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!isdigit(c)) return false;
    }
    return true;
}

void showMenu() {
    cout << "\n--- Smart Fridge Manager ---" << endl;
    cout << "1. Add Item" << endl;
    cout << "2. View Inventory" << endl;
    cout << "3. Check Expiry" << endl;
    cout << "4. Categorize Items" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    Fridge myFridge;

    // We use a string buffer for the menu choice instead of 'cin >> int'.
    // This prevents the "Input Stream Failure" bug where entering a float (1.0)
    // or string ("abc") causes the program to crash or skip subsequent inputs.
    string inputBuffer; // Stores raw input for menu selection
    int choice = 0;
    string name, category, date, currentDate;

    while (true) {
        showMenu();

        // --- ROBUST MENU INPUT HANDLING ---
        // Instead of 'cin >> choice', we read the whole line.
        // This solves the bug where "1.0" or "1 2" corrupts the next step.
        getline(cin, inputBuffer);
        inputBuffer = trim(inputBuffer);

        if (!isInteger(inputBuffer)) {
            cout << "Invalid input. Please enter a whole number (1-5)." << endl;
            continue; // Skip the rest and show menu again
        }

        // Convert validated string to integer
        try {
            choice = stoi(inputBuffer);
        } catch (...) {
            cout << "Invalid input." << endl;
            continue;
        }
        // ----------------------------------

        switch (choice) {
        case 1: // Add Item
            // 1. Name Validation
            do {
                cout << "Enter Item Name: ";
                getline(cin, name);
                name = trim(name);
                if (!isValidName(name)) {
                    cout << "Error: Name cannot be empty or symbols/numbers only." << endl;
                }
            } while (!isValidName(name));

            // DUPLICATE CHECK (Soft Warning)
            if (myFridge.hasItem(name)) {
                cout << ">> NOTE: You already have '" << name << "' in the fridge." << endl;
                cout << ">> Adding a duplicate instance..." << endl;
            }

            // 2. Category Validation
            do {
                cout << "Enter Category (e.g., Dairy, Produce): ";
                getline(cin, category);
                category = trim(category);
                if (!isValidName(category)) {
                    cout << "Error: Category cannot be empty or symbols/numbers only." << endl;
                }
            } while (!isValidName(category));

            // 3. Date Validation
            do {
                cout << "Enter Expiry Date (YYYY-MM-DD): ";
                getline(cin, date);
                date = trim(date);
                if (!Fridge::isValidDate(date)) {
                    cout << "Error: Invalid date! Format must be YYYY-MM-DD and represent a real day." << endl;
                }
            } while (!Fridge::isValidDate(date));

            myFridge.addItem(Item(name, category, date));
            break;

        case 2: // View Inventory
            myFridge.viewInventory();
            break;

        case 3: // Check Expiry
            do {
                cout << "Enter Today's Date (YYYY-MM-DD) to check against: ";
                getline(cin, currentDate);
                currentDate = trim(currentDate);
                if (!Fridge::isValidDate(currentDate)) {
                    cout << "Error: Invalid date format or impossible date." << endl;
                }
            } while (!Fridge::isValidDate(currentDate));

            myFridge.checkExpiringItems(currentDate);
            break;

        case 4: // Categorize
            myFridge.groupItemsByCategory();
            break;

        case 5: // Exit
            cout << "Exiting Smart Fridge Manager. Goodbye!" << endl;
            return 0;

        default:
            cout << "Invalid choice. Please enter 1-5." << endl;
        }
    }
}
