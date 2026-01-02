/**
 * Fridge.h
 *
 * Description: Declaration of the Fridge class. Manages the inventory list
 * and provides functionality to add, view, filter, and categorize items.
 */

#ifndef FRIDGE_H
#define FRIDGE_H

#include <vector>
#include <string>
#include <map>
#include "Item.h"

using namespace std;

class Fridge {
private:
    // We use std::vector for dynamic memory management.
    // This allows the inventory to grow indefinitely without manual memory allocation.
    vector<Item> inventory; // Stores the list of food items [cite: 44]

    // Helper method to parse date string (YYYY-MM-DD) into seconds since epoch
    // Returns time_t for comparison, or -1 if format is invalid.
    long parseDate(string dateStr) const;

public:
    // Adds an item to the inventory
    void addItem(const Item& item);

    // Displays all items currently in the fridge
    void viewInventory() const;

    // Checks and displays items expiring within 3 days relative to currentDate
    void checkExpiringItems(string currentDate) const;

    // Groups items by category and displays them
    void groupItemsByCategory() const;

    // Static helper to validate date string strictly
    static bool isValidDate(string dateStr);

    // Checks if an item name already exists in the inventory
    bool hasItem(const string& name) const;
};

#endif // FRIDGE_H
