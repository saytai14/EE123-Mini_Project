// ============================================================
// File    : operator.cpp
// Project : Campus Smart Vending Machine (EEE123 Mini Project)
// Programmers: [Name 1], [Name 2], [Name 3], [Name 4]
// Purpose : Operator (administrator) functions
// ============================================================
#include <iostream>
#include "vending.h"
using namespace std;

// Programmers: [Name 4]
// Purpose: Ask for the operator password (max MAX_LOGIN_TRIES attempts)
//          Returns true if the password is correct
bool checkPassword() {
    for (int attempt = 1; attempt <= MAX_LOGIN_TRIES; attempt++) {
        cout << "Enter operator password: ";
        string input = readLine();
        if (input == OPERATOR_PASSWORD) {
            cout << "Access granted.\n";
            return true;
        }
        cout << "Wrong password. Attempts left: "
             << (MAX_LOGIN_TRIES - attempt) << "\n";
    }
    cout << "Too many wrong attempts. Returning to main menu.\n";
    return false;
}

// Programmers: [Name 4]
// Purpose: Display the operator menu
void showOperatorMenu() {
    cout << "\n---------- OPERATOR MENU ----------\n";
    cout << "1. View all products\n";
    cout << "2. Restock a product\n";
    cout << "3. Sales summary\n";
    cout << "4. Back to main menu\n";
}

// Programmers: [Name 4]
// Purpose: Add quantity to a product's stock. Refuses if quantity is not
//          positive or the stock would exceed MAX_STOCK. Returns success.
bool restockProduct(Product& item, int quantity) {
    if (quantity <= 0) return false;
    if (item.stock + quantity > MAX_STOCK) return false;
    item.stock += quantity;
    return true;
}

// Programmers: [Name 4]
// Purpose: Operator sequence to restock one product
void operatorRestock(vector<Product>& products) {
    displayProducts(products);
    int id = getValidInt("\nEnter product ID to restock (0 to cancel): ", 0, MAX_ID);
    if (id == 0) {
        cout << "Cancelled.\n";
        return;
    }

    int index = findProduct(products, id);
    if (index < 0) {
        cout << "Product ID " << id << " does not exist.\n";
        return;
    }

    int space = MAX_STOCK - products[index].stock;
    if (space == 0) {
        cout << products[index].name << " is already full (" << MAX_STOCK << ").\n";
        return;
    }

    cout << products[index].name << ": current stock " << products[index].stock
         << ", can add up to " << space << ".\n";
    int quantity = getValidInt("Quantity to add (0 to cancel): ", 0, space);
    if (quantity == 0) {
        cout << "Cancelled.\n";
        return;
    }

    if (restockProduct(products[index], quantity)) {
        cout << "Restocked " << products[index].name << ". New stock = "
             << products[index].stock << "\n";
        saveProducts(products, DATA_FILE);
    } else {
        cout << "Restock failed.\n";
    }
}

// Programmers: [Name 4]
// Purpose: Show total sales, items sold and the products that need restocking
void showSalesSummary(const vector<Product>& products, long totalSales, int itemsSold) {
    cout << "\n------------ SALES SUMMARY ------------\n";
    cout << "Items sold      : " << itemsSold << "\n";
    cout << "Total sales (RM): " << formatMoney(totalSales) << "\n";
    cout << "Products needing restock (stock <= " << LOW_STOCK << "):\n";
    bool any = false;
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].stock <= LOW_STOCK) {
            cout << "  - " << products[i].name << " (ID " << products[i].id
                 << ", stock " << products[i].stock << ")\n";
            any = true;
        }
    }
    if (!any) cout << "  None\n";
}

// Programmers: [Name 4]
// Purpose: Operator mode: password check, then operator menu loop
void operatorMode(vector<Product>& products, long& totalSales, int& itemsSold) {
    if (!checkPassword()) return;

    int choice = 0;
    do {
        showOperatorMenu();
        choice = getValidInt("Choose (1-4): ", 1, 4);
        if (choice == 1)      displayProducts(products);
        else if (choice == 2) operatorRestock(products);
        else if (choice == 3) showSalesSummary(products, totalSales, itemsSold);
    } while (choice != 4);
}
