// ============================================================
// File    : vending.h
// Project : Campus Smart Vending Machine (EEE123 Mini Project)
// Programmers: [Name 1], [Name 2], [Name 3], [Name 4]
//              [Matric No. 1-4]
// Purpose : Shared structure, constants and function declarations
// ============================================================
#ifndef VENDING_H
#define VENDING_H

#include <string>
#include <vector>

// ---------------- Assumptions (also stated in the report) ----------------
// 1. All money is stored as integer cents (RM 1.50 = 150) to avoid
//    floating-point errors.
// 2. Each product slot holds at most MAX_STOCK items.
// 3. A product is "low stock" when stock <= LOW_STOCK.
// 4. Only cash payment is simulated; one insertion is at most RM 100.00.
// 5. Sales totals are for the current run of the program.
// 6. The operator password is fixed in the code (OPERATOR_PASSWORD).
// -------------------------------------------------------------------------

const int  MAX_STOCK         = 50;
const int  LOW_STOCK         = 2;
const int  MAX_ID            = 999999;
const long MAX_INSERT_CENTS  = 10000;      // RM 100.00 per insertion
const int  MAX_LOGIN_TRIES   = 3;
const std::string OPERATOR_PASSWORD = "1234";
const std::string DATA_FILE  = "products.txt";
const std::string STUDENT_FILE = "student.txt";

// One product in the machine (data encapsulation of a product)
struct Product {
    int         id;
    std::string name;
    long        price;   // in cents
    int         stock;
};

// One student prepaid account (data encapsulation of a student balance)
struct Student {
    std::string matricId;
    std::string name;
    long        balance; // in cents
};

// ---------------- utils.cpp ----------------
std::string readLine();
int         getValidInt(const std::string& prompt, int minVal, int maxVal);
long        getValidMoney(const std::string& prompt, long minCents, long maxCents);
bool        parseInt(const std::string& text, int& value);
bool        parseMoney(const std::string& text, long& cents);
std::string formatMoney(long cents);
std::string trimText(const std::string& text);

// ---------------- file_ops.cpp ----------------
bool loadProducts(std::vector<Product>& products, const std::string& filename);
bool saveProducts(const std::vector<Product>& products, const std::string& filename);
bool loadStudents(std::vector<Student>& students, const std::string& filename);
bool saveStudents(const std::vector<Student>& students, const std::string& filename);

// ---------------- customer.cpp ----------------
void showWelcome();
void showMainMenu();
void displayProducts(const std::vector<Product>& products);
int  findProduct(const std::vector<Product>& products, int id);
int  findStudent(const std::vector<Student>& students, const std::string& matricId);
bool processPayment(long price, long& change);
bool processPrepaidPayment(std::vector<Student>& students, long price);
void updateStock(Product& item);
void customerMode(std::vector<Product>& products, std::vector<Student>& students,
                  long& totalSales, int& itemsSold);

// ---------------- operator.cpp ----------------
bool checkPassword();
void showOperatorMenu();
bool restockProduct(Product& item, int quantity);
void operatorRestock(std::vector<Product>& products);
void showSalesSummary(const std::vector<Product>& products, long totalSales, int itemsSold);
void operatorMode(std::vector<Product>& products, long& totalSales, int& itemsSold);

#endif
