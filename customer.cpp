// ============================================================
// File    : customer.cpp
// Project : Campus Smart Vending Machine (EEE123 Mini Project)
// Programmers: [Name 1], [Name 2], [Name 3], [Name 4]
// Purpose : Main menu and customer purchase functions
// ============================================================
#include <iostream>
#include <iomanip>
#include <cctype>
#include "vending.h"
using namespace std;

// Programmers: [Name 3]
// Purpose: Display the program title
void showWelcome() {
    cout << "==========================================\n";
    cout << "     CAMPUS SMART VENDING MACHINE\n";
    cout << "==========================================\n";
}

// Programmers: [Name 3]
// Purpose: Display the main menu
void showMainMenu() {
    cout << "\n------------- MAIN MENU -------------\n";
    cout << "1. Customer (buy a product)\n";
    cout << "2. Operator (restock / sales summary)\n";
    cout << "3. Exit\n";
}

// Programmers: [Name 3]
// Purpose: Display all products with price, stock and stock status
void displayProducts(const vector<Product>& products) {
    cout << "\n" << left << setw(8) << "ID" << setw(24) << "Name"
         << right << setw(12) << "Price (RM)" << setw(8) << "Stock"
         << "  Status\n";
    cout << string(62, '-') << "\n";
    for (size_t i = 0; i < products.size(); i++) {
        cout << left << setw(8) << products[i].id
             << setw(24) << products[i].name
             << right << setw(12) << formatMoney(products[i].price)
             << setw(8) << products[i].stock << "  ";
        if (products[i].stock == 0)              cout << "Sold out";
        else if (products[i].stock <= LOW_STOCK) cout << "Low stock";
        cout << "\n";
    }
}

// Programmers: [Name 3]
// Purpose: Find a product by ID; returns its index, or -1 if not found
int findProduct(const vector<Product>& products, int id) {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].id == id) return (int)i;
    }
    return -1;
}

// Purpose: Find a student account by Matric ID (case-insensitive);
//          returns its index, or -1 if not found
int findStudent(const vector<Student>& students, const string& matricId) {
    string target = matricId;
    for (size_t k = 0; k < target.size(); k++)
        target[k] = (char)toupper((unsigned char)target[k]);

    for (size_t i = 0; i < students.size(); i++) {
        string current = students[i].matricId;
        for (size_t k = 0; k < current.size(); k++)
            current[k] = (char)toupper((unsigned char)current[k]);
        if (current == target) return (int)i;
    }
    return -1;
}

// Programmers: [Name 3]
// Purpose: Collect cash until it covers the price. The customer may enter
//          0 to cancel (money inserted so far is refunded).
//          Returns true if paid (change is set), false if cancelled.
bool processPayment(long price, long& change) {
    long inserted = 0;
    while (inserted < price) {
        cout << "Amount still needed: RM " << formatMoney(price - inserted) << "\n";
        long coin = getValidMoney("Insert money in RM (0 to cancel): ",
                                  0, MAX_INSERT_CENTS);
        if (coin == 0) {
            if (inserted > 0)
                cout << "Cancelled. Refunded RM " << formatMoney(inserted) << ".\n";
            else
                cout << "Cancelled.\n";
            return false;
        }
        inserted += coin;
    }
    change = inserted - price;
    return true;
}

// Purpose: Pay using a student's prepaid balance (identified by Matric ID).
//          Offers optional top-up if balance is insufficient.
//          Returns true if paid, false if cancelled.
bool processPrepaidPayment(vector<Student>& students, long price) {
    int sIdx = -1;
    while (true) {
        cout << "Enter Matric ID (0 to cancel): ";
        string matricId = readLine();
        if (matricId == "0") {
            cout << "Cancelled.\n";
            return false;
        }
        sIdx = findStudent(students, matricId);
        if (sIdx >= 0) break;
        cout << "  Student ID \"" << matricId << "\" not found.\n";
    }

    cout << "Student: " << students[sIdx].name
         << " (" << students[sIdx].matricId << ")"
         << " | Balance: RM " << formatMoney(students[sIdx].balance) << "\n";

    while (students[sIdx].balance < price) {
        cout << "Insufficient balance. Need RM "
             << formatMoney(price - students[sIdx].balance) << " more.\n";
        int opt = getValidInt("Top up balance now? (1 = Yes, 0 = Cancel): ", 0, 1);
        if (opt == 0) {
            cout << "Cancelled.\n";
            return false;
        }
        long topUp = getValidMoney("Enter top-up amount in RM (0 to cancel): ",
                                   0, MAX_INSERT_CENTS);
        if (topUp == 0) {
            cout << "Cancelled.\n";
            return false;
        }
        students[sIdx].balance += topUp;
        saveStudents(students, STUDENT_FILE);
        cout << "Top-up successful. New balance: RM "
             << formatMoney(students[sIdx].balance) << "\n";
    }

    students[sIdx].balance -= price;
    saveStudents(students, STUDENT_FILE);
    cout << "Paid via Student Balance. Remaining balance: RM "
         << formatMoney(students[sIdx].balance) << "\n";
    return true;
}

// Programmers: [Name 3]
// Purpose: Reduce the stock of a product by one (only if stock > 0)
void updateStock(Product& item) {
    if (item.stock > 0) item.stock--;
}

// Programmers: [Name 3]
// Purpose: Full customer purchase sequence for one product
void customerMode(vector<Product>& products, vector<Student>& students,
                  long& totalSales, int& itemsSold) {
    displayProducts(products);
    int id = getValidInt("\nEnter product ID (0 to cancel): ", 0, MAX_ID);
    if (id == 0) {
        cout << "Cancelled.\n";
        return;
    }

    int index = findProduct(products, id);
    if (index < 0) {
        cout << "Product ID " << id << " does not exist.\n";
        return;
    }
    if (products[index].stock == 0) {
        cout << products[index].name << " is SOLD OUT.\n";
        return;
    }

    cout << "You selected: " << products[index].name
         << " - RM " << formatMoney(products[index].price) << "\n";

    cout << "\nSelect payment method:\n";
    cout << "1. Cash\n";
    cout << "2. Prepaid Student Balance\n";
    int payMethod = getValidInt("Choose (1-2, 0 to cancel): ", 0, 2);
    if (payMethod == 0) {
        cout << "Cancelled.\n";
        return;
    }

    long change = 0;
    bool paid = false;
    if (payMethod == 1) {
        paid = processPayment(products[index].price, change);
    } else {
        paid = processPrepaidPayment(students, products[index].price);
    }
    if (!paid) return;

    updateStock(products[index]);
    totalSales += products[index].price;
    itemsSold++;

    cout << "\nPayment accepted. Please take your " << products[index].name << ".\n";
    if (payMethod == 1) {
        cout << "Change returned: RM " << formatMoney(change) << "\n";
    }
    cout << "Thank you!\n";
    if (products[index].stock <= LOW_STOCK)
        cout << "[Note: " << products[index].name << " is now low in stock.]\n";

    saveProducts(products, DATA_FILE);
}
