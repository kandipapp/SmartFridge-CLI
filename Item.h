/**
 * Item.h
 *
 * Description: Declaration of the Item class representing a food item in the smart fridge.
 * Contains attributes for name, category, and expiry date.
 */

#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <iostream>

using namespace std;

class Item {
private:
    string name;        // Name of the food item
    string category;    // Category (e.g., Dairy, Produce)
    string expiryDate;  // Format: YYYY-MM-DD

public:
    // Constructor to initialize an item
    Item(string n, string c, string e);

    // Getters for accessing private attributes
    string getName() const;
    string getCategory() const;
    string getExpiryDate() const;

    // Display method to print item details to console
    void display() const;
};

#endif // ITEM_H
