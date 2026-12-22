// ============================================================
// File    : file_ops.cpp
// Project : Campus Smart Vending Machine (EEE123 Mini Project)
// Programmers: [Name 1], [Name 2], [Name 3], [Name 4]
// Purpose : Read and write the product data file
// ============================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <cctype>
#include "vending.h"
using namespace std;

// Helper: Replace all occurrences of one character with another
static string replaceChar(string text, char from, char to) {
    for (size_t i = 0; i < text.size(); i++)
        if (text[i] == from) text[i] = to;
    return text;
}

// Helper: Compare two strings case-insensitively
static bool sameIgnoreCase(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (toupper((unsigned char)a[i]) != toupper((unsigned char)b[i]))
            return false;
    }
    return true;
}

// Helper: Replace target file with its temporary file
static bool commitTempFile(const string& tempName, const string& filename) {
    remove(filename.c_str());
    if (rename(tempName.c_str(), filename.c_str()) != 0) {
        cout << "ERROR: Could not replace \"" << filename
             << "\". Latest data is kept in \"" << tempName << "\".\n";
        return false;
    }
    return true;
}

// Programmers: [Name 2]
// Purpose: Load products from the data file into the vector.
//          File line format:  id name_with_underscores price stock
//          Lines starting with # and blank lines are ignored.
//          Invalid or duplicate lines are skipped with a warning.
//          Returns true only if at least one valid product was loaded.
bool loadProducts(vector<Product>& products, const string& filename) {
    products.clear();
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "ERROR: Cannot open data file \"" << filename << "\".\n";
        return false;
    }

    string line;
    int lineNo = 0;
    while (getline(file, line)) {
        lineNo++;
        line = trimText(line);
        if (line.empty() || line[0] == '#') continue;

        istringstream in(line);
        string idText, name, priceText, stockText, extra;
        Product item;
        bool ok = (in >> idText >> name >> priceText >> stockText) && !(in >> extra);

        if (ok) ok = parseInt(idText, item.id) && item.id >= 1 && item.id <= MAX_ID;
        if (ok) ok = parseMoney(priceText, item.price) && item.price > 0;
        if (ok) ok = parseInt(stockText, item.stock) && item.stock <= MAX_STOCK;

        if (ok) {
            for (size_t i = 0; i < products.size(); i++) {
                if (products[i].id == item.id) { ok = false; break; }
            }
        }

        if (!ok) {
            cout << "WARNING: Line " << lineNo << " in " << filename
                 << " is invalid and was skipped.\n";
            continue;
        }

        for (size_t i = 0; i < name.size(); i++)
            if (name[i] == '_') name[i] = ' ';
        item.name = name;
        products.push_back(item);
    }
    file.close();

    if (products.empty()) {
        cout << "ERROR: No valid products found in \"" << filename << "\".\n";
        return false;
    }
    return true;
}

// Purpose: Load student prepaid accounts from file.
//          File line format:  matricId name_with_underscores balance(RM)
//          Lines starting with # and blank lines are ignored.
//          Returns true only if at least one valid student was loaded.
bool loadStudents(vector<Student>& students, const string& filename) {
    students.clear();
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "ERROR: Cannot open student file \"" << filename << "\".\n";
        return false;
    }

    string line;
    int lineNo = 0;
    while (getline(file, line)) {
        lineNo++;
        line = trimText(line);
        if (line.empty() || line[0] == '#') continue;

        istringstream in(line);
        string matricId, name, balanceText, extra;
        Student item;
        bool ok = (in >> matricId >> name >> balanceText) && !(in >> extra);

        if (ok) ok = !matricId.empty() && matricId != "0";
        if (ok) ok = parseMoney(balanceText, item.balance);

        if (ok) {
            for (size_t i = 0; i < students.size(); i++) {
                if (sameIgnoreCase(students[i].matricId, matricId)) {
                    ok = false;
                    break;
                }
            }
        }

        if (!ok) {
            cout << "WARNING: Line " << lineNo << " in " << filename
                 << " is invalid and was skipped.\n";
            continue;
        }

        item.matricId = matricId;
        item.name = replaceChar(name, '_', ' ');
        students.push_back(item);
    }
    file.close();

    if (students.empty()) {
        cout << "ERROR: No valid students found in \"" << filename << "\".\n";
        return false;
    }
    return true;
}

// Programmers: [Name 2]
// Purpose: Save the products to the data file. Writes a temporary file
//          first so the original data is not destroyed if writing fails.
bool saveProducts(const vector<Product>& products, const string& filename) {
    string tempName = filename + ".tmp";
    ofstream out(tempName.c_str());
    if (!out.is_open()) {
        cout << "ERROR: Cannot write to \"" << tempName << "\".\n";
        return false;
    }

    out << "# id name price(RM) stock\n";
    for (size_t i = 0; i < products.size(); i++) {
        out << products[i].id << " " << replaceChar(products[i].name, ' ', '_') << " "
            << formatMoney(products[i].price) << " "
            << products[i].stock << "\n";
    }
    out.close();
    if (out.fail()) {
        cout << "ERROR: Failed while writing the data file.\n";
        return false;
    }

    return commitTempFile(tempName, filename);
}

// Purpose: Save student prepaid balances to file using a temporary file first.
bool saveStudents(const vector<Student>& students, const string& filename) {
    string tempName = filename + ".tmp";
    ofstream out(tempName.c_str());
    if (!out.is_open()) {
        cout << "ERROR: Cannot write to \"" << tempName << "\".\n";
        return false;
    }

    out << "# matricId name balance(RM)\n";
    for (size_t i = 0; i < students.size(); i++) {
        out << students[i].matricId << " "
            << replaceChar(students[i].name, ' ', '_') << " "
            << formatMoney(students[i].balance) << "\n";
    }
    out.close();
    if (out.fail()) {
        cout << "ERROR: Failed while writing the student file.\n";
        return false;
    }

    return commitTempFile(tempName, filename);
}
