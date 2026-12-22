// ============================================================
// File    : main.cpp
// Project : Campus Smart Vending Machine (EEE123 Mini Project)
// Programmers: [Name 1], [Name 2], [Name 3], [Name 4]
//              [Matric No. 1-4]
// Purpose : Main program. Only calls functions to show the full
//           sequence: load data -> menu loop -> save data.
// ============================================================
#include <iostream>
#include <vector>
#include "vending.h"
using namespace std;

int main() {
    vector<Product> products;
    vector<Student> students;
    long totalSales = 0;
    int  itemsSold  = 0;

    showWelcome();
    if (!loadProducts(products, DATA_FILE)) {
        cout << "Program cannot start without product data.\n";
        return 1;
    }
    if (!loadStudents(students, STUDENT_FILE)) {
        cout << "Program cannot start without student data.\n";
        return 1;
    }

    int choice = 0;
    do {
        showMainMenu();
        choice = getValidInt("Choose (1-3): ", 1, 3);
        if (choice == 1)      customerMode(products, students, totalSales, itemsSold);
        else if (choice == 2) operatorMode(products, totalSales, itemsSold);
    } while (choice != 3);

    saveProducts(products, DATA_FILE);
    saveStudents(students, STUDENT_FILE);
    cout << "\nThank you for using the Campus Smart Vending Machine. Goodbye!\n";
    return 0;
}
