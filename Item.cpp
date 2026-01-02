/**
 * Item.cpp
 *
 * Description: Implementation of the Item class methods.
 *
 */

#include "Item.h"

// Constructor
Item::Item(string n, string c, string e) : name(n), category(c), expiryDate(e) {}

// Returns the name of the item
string Item::getName() const {
    return name;
}

// Returns the category of the item
string Item::getCategory() const {
    return category;
}

// Returns the expiry date string
string Item::getExpiryDate() const {
    return expiryDate;
}

// Displays the item details in a formatted manner
void Item::display() const {
    cout << " - " << name << " (" << category << ") | Expires: " << expiryDate << endl;
}
