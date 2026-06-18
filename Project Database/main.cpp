#include <stdlib.h>
#include <iostream>
#include <string>
#include <iomanip>  
#include "mysql_connection.h"
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/prepared_statement.h>

using namespace std;

const string server = "tcp://127.0.0.1:3306";
const string username = "root";
const string password = "";


// MENU DISPLAY FUNCTIONS
void displayMainMenu() {
    cout << "\n=========================================\n";
    cout << "      SUPERMARKET INVENTORY SYSTEM\n";
    cout << "=========================================\n";
    cout << "1. Manage Categories\n";
    cout << "2. Manage Suppliers\n";
    cout << "3. Manage Brands\n";
    cout << "4. Manage Store Aisles\n";
    cout << "5. Manage Products Inventory\n";
    cout << "6. Exit System\n";
    cout << "=========================================\n";
    cout << "Choose an option (1-6): ";
}

// 2. CATEGORIES MANAGEMENT
void manageCategories(sql::Connection* con) {
    int choice = 0;
    sql::PreparedStatement* pstmt;
    sql::Statement* stmt;
    sql::ResultSet* res;

    while (choice != 5) {
        cout << "\n--- MANAGE CATEGORIES ---\n";
        cout << "1. Add Category\n2. Update Category Description\n3. Delete Category\n4. View All\n5. Back\nSelect: ";
        cin >> choice;

        if (choice == 1) {
            string name, desc;
            cout << "Category Name: "; cin.ignore(); getline(cin, name);
            cout << "Description: "; getline(cin, desc);
            pstmt = con->prepareStatement("INSERT INTO Categories (category_name, description) VALUES (?,?)");
            pstmt->setString(1, name); pstmt->setString(2, desc);
            pstmt->execute(); cout << "[SUCCESS] Category Added.\n"; delete pstmt;
        }
        else if (choice == 2) {
            int id; string newDesc;
            cout << "Category ID to Update: "; cin >> id;
            cout << "New Description: "; cin.ignore(); getline(cin, newDesc);
            pstmt = con->prepareStatement("UPDATE Categories SET description = ? WHERE category_id = ?");
            pstmt->setString(1, newDesc); pstmt->setInt(2, id);
            if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Updated.\n"; else cout << "[FAILED] ID Not Found.\n";
            delete pstmt;
        }
        else if (choice == 3) {
            int id; cout << "Category ID to Delete: "; cin >> id;
            pstmt = con->prepareStatement("DELETE FROM Categories WHERE category_id = ?");
            pstmt->setInt(1, id);
            try {
                if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Deleted.\n"; else cout << "[FAILED] ID Not Found.\n";
            }
            catch (sql::SQLException& e) {
                cout << "[ERROR] Cannot delete because a Product is currently using this Category!\n";
            }
            delete pstmt;
        }
        else if (choice == 4) {
            stmt = con->createStatement(); res = stmt->executeQuery("SELECT * FROM Categories");
            cout << "\nID\tName\t\tDescription\n-------------------------------------------------\n";
            while (res->next()) cout << res->getInt("category_id") << "\t" << res->getString("category_name") << "\t\t" << res->getString("description") << "\n";
            delete res; delete stmt;
        }
    }
}


// 3. SUPPLIERS MANAGEMENT
void manageSuppliers(sql::Connection* con) {
    int choice = 0;
    sql::PreparedStatement* pstmt; sql::Statement* stmt; sql::ResultSet* res;

    while (choice != 5) {
        cout << "\n--- MANAGE SUPPLIERS ---\n";
        cout << "1. Add Supplier\n2. Update Contact\n3. Delete Supplier\n4. View All\n5. Back\nSelect: ";
        cin >> choice;

        if (choice == 1) {
            string name, contact;
            cout << "Company Name: "; cin.ignore(); getline(cin, name);
            cout << "Contact Number: "; getline(cin, contact);
            pstmt = con->prepareStatement("INSERT INTO Suppliers (company_name, contact) VALUES (?,?)");
            pstmt->setString(1, name); pstmt->setString(2, contact);
            pstmt->execute(); cout << "[SUCCESS] Supplier Added.\n"; delete pstmt;
        }
        else if (choice == 2) {
            int id; string newContact;
            cout << "Supplier ID to Update: "; cin >> id;
            cout << "New Contact: "; cin.ignore(); getline(cin, newContact);
            pstmt = con->prepareStatement("UPDATE Suppliers SET contact = ? WHERE supplier_id = ?");
            pstmt->setString(1, newContact); pstmt->setInt(2, id);
            if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Updated.\n"; else cout << "[FAILED] ID Not Found.\n";
            delete pstmt;
        }
        else if (choice == 3) {
            int id; cout << "Supplier ID to Delete: "; cin >> id;
            pstmt = con->prepareStatement("DELETE FROM Suppliers WHERE supplier_id = ?");
            pstmt->setInt(1, id);
            try { if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Deleted.\n"; else cout << "[FAILED] ID Not Found.\n"; }
            catch (sql::SQLException& e) { cout << "[ERROR] Cannot delete. Supplier is linked to a Product!\n"; }
            delete pstmt;
        }
        else if (choice == 4) {
            stmt = con->createStatement(); res = stmt->executeQuery("SELECT * FROM Suppliers");
            cout << "\nID\tCompany Name\tContact\n-------------------------------------------------\n";
            while (res->next()) cout << res->getInt("supplier_id") << "\t" << res->getString("company_name") << "\t" << res->getString("contact") << "\n";
            delete res; delete stmt;
        }
    }
}


// 4. BRANDS MANAGEMENT
void manageBrands(sql::Connection* con) {
    int choice = 0;
    sql::PreparedStatement* pstmt; sql::Statement* stmt; sql::ResultSet* res;

    while (choice != 5) {
        cout << "\n--- MANAGE BRANDS ---\n";
        cout << "1. Add Brand\n2. Update Origin\n3. Delete Brand\n4. View All\n5. Back\nSelect: ";
        cin >> choice;

        if (choice == 1) {
            string name, origin;
            cout << "Brand Name: "; cin.ignore(); getline(cin, name);
            cout << "Country of Origin: "; getline(cin, origin);
            pstmt = con->prepareStatement("INSERT INTO Brands (brand_name, origin) VALUES (?,?)");
            pstmt->setString(1, name); pstmt->setString(2, origin);
            pstmt->execute(); cout << "[SUCCESS] Brand Added.\n"; delete pstmt;
        }
        else if (choice == 2) {
            int id; string newOrigin;
            cout << "Brand ID to Update: "; cin >> id;
            cout << "New Origin: "; cin.ignore(); getline(cin, newOrigin);
            pstmt = con->prepareStatement("UPDATE Brands SET origin = ? WHERE brand_id = ?");
            pstmt->setString(1, newOrigin); pstmt->setInt(2, id);
            if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Updated.\n"; else cout << "[FAILED] ID Not Found.\n";
            delete pstmt;
        }
        else if (choice == 3) {
            int id; cout << "Brand ID to Delete: "; cin >> id;
            pstmt = con->prepareStatement("DELETE FROM Brands WHERE brand_id = ?");
            pstmt->setInt(1, id);
            try { if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Deleted.\n"; else cout << "[FAILED] ID Not Found.\n"; }
            catch (sql::SQLException& e) { cout << "[ERROR] Cannot delete. Brand is linked to a Product!\n"; }
            delete pstmt;
        }
        else if (choice == 4) {
            stmt = con->createStatement(); res = stmt->executeQuery("SELECT * FROM Brands");
            cout << "\nID\tBrand Name\tOrigin\n-------------------------------------------------\n";
            while (res->next()) cout << res->getInt("brand_id") << "\t" << res->getString("brand_name") << "\t" << res->getString("origin") << "\n";
            delete res; delete stmt;
        }
    }
}

// 5. STORE AISLES MANAGEMENT
void manageAisles(sql::Connection* con) {
    int choice = 0;
    sql::PreparedStatement* pstmt; sql::Statement* stmt; sql::ResultSet* res;

    while (choice != 5) {
        cout << "\n--- MANAGE AISLES ---\n";
        cout << "1. Add Aisle\n2. Update Section Name\n3. Delete Aisle\n4. View All\n5. Back\nSelect: ";
        cin >> choice;

        if (choice == 1) {
            string num, sec;
            cout << "Aisle Number (e.g., A1): "; cin.ignore(); getline(cin, num);
            cout << "Section Name: "; getline(cin, sec);
            pstmt = con->prepareStatement("INSERT INTO Store_Aisles (aisle_number, section) VALUES (?,?)");
            pstmt->setString(1, num); pstmt->setString(2, sec);
            pstmt->execute(); cout << "[SUCCESS] Aisle Added.\n"; delete pstmt;
        }
        else if (choice == 2) {
            int id; string newSec;
            cout << "Aisle ID to Update: "; cin >> id;
            cout << "New Section Name: "; cin.ignore(); getline(cin, newSec);
            pstmt = con->prepareStatement("UPDATE Store_Aisles SET section = ? WHERE aisle_id = ?");
            pstmt->setString(1, newSec); pstmt->setInt(2, id);
            if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Updated.\n"; else cout << "[FAILED] ID Not Found.\n";
            delete pstmt;
        }
        else if (choice == 3) {
            int id; cout << "Aisle ID to Delete: "; cin >> id;
            pstmt = con->prepareStatement("DELETE FROM Store_Aisles WHERE aisle_id = ?");
            pstmt->setInt(1, id);
            try { if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Deleted.\n"; else cout << "[FAILED] ID Not Found.\n"; }
            catch (sql::SQLException& e) { cout << "[ERROR] Cannot delete. Aisle is linked to a Product!\n"; }
            delete pstmt;
        }
        else if (choice == 4) {
            stmt = con->createStatement(); res = stmt->executeQuery("SELECT * FROM Store_Aisles");
            cout << "\nID\tNumber\tSection\n-------------------------------------------------\n";
            while (res->next()) cout << res->getInt("aisle_id") << "\t" << res->getString("aisle_number") << "\t" << res->getString("section") << "\n";
            delete res; delete stmt;
        }
    }
}


// 6. PRODUCTS MANAGEMENT 
void manageProducts(sql::Connection* con) {
    int choice = 0;
    sql::PreparedStatement* pstmt; sql::Statement* stmt; sql::ResultSet* res;

    while (choice != 6) {
        cout << "\n--- MANAGE PRODUCTS ---\n";
        cout << "1. Add New Product\n2. Update Stock Quantity\n3. Delete Product\n4. Search Product (Full Details)\n5. View All\n6. Back\nSelect: ";
        cin >> choice;

        if (choice == 1) {
            string name; int qty, cat, sup, brnd, aisle; double price;
            cout << "Product Name: "; cin.ignore(); getline(cin, name);
            cout << "Quantity: "; cin >> qty;
            cout << "Price: RM "; cin >> price;
            cout << "Category ID: "; cin >> cat;
            cout << "Supplier ID: "; cin >> sup;
            cout << "Brand ID: "; cin >> brnd;
            cout << "Aisle ID: "; cin >> aisle;

            pstmt = con->prepareStatement("INSERT INTO Products(name, quantity, price, category_id, supplier_id, brand_id, aisle_id) VALUES(?,?,?,?,?,?,?)");
            pstmt->setString(1, name); pstmt->setInt(2, qty); pstmt->setDouble(3, price);
            pstmt->setInt(4, cat); pstmt->setInt(5, sup); pstmt->setInt(6, brnd); pstmt->setInt(7, aisle);
            try {
                pstmt->execute(); cout << "[SUCCESS] Product added to inventory.\n";
            }
            catch (sql::SQLException& e) {
                cout << "[ERROR] One of the IDs you entered does not exist in the other tables!\n";
            }
            delete pstmt;
        }
        else if (choice == 2) {
            int id, newQty;
            cout << "Product ID to Update: "; cin >> id;
            cout << "New Quantity: "; cin >> newQty;
            pstmt = con->prepareStatement("UPDATE Products SET quantity = ? WHERE product_id = ?");
            pstmt->setInt(1, newQty); pstmt->setInt(2, id);
            if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Quantity updated.\n"; else cout << "[FAILED] ID not found.\n";
            delete pstmt;
        }
        else if (choice == 3) {
            int id;
            cout << "Product ID to Delete: "; cin >> id;
            pstmt = con->prepareStatement("DELETE FROM Products WHERE product_id = ?");
            pstmt->setInt(1, id);
            if (pstmt->executeUpdate() > 0) cout << "[SUCCESS] Product deleted.\n"; else cout << "[FAILED] ID not found.\n";
            delete pstmt;
        }
        else if (choice == 4) {
            string searchName;
            cout << "Search Product Name: "; cin.ignore(); getline(cin, searchName);

            pstmt = con->prepareStatement("SELECT p.name, p.quantity, p.price, c.category_name, s.company_name, b.brand_name, a.aisle_number FROM Products p JOIN Categories c ON p.category_id = c.category_id JOIN Suppliers s ON p.supplier_id = s.supplier_id JOIN Brands b ON p.brand_id = b.brand_id JOIN Store_Aisles a ON p.aisle_id = a.aisle_id WHERE p.name = ?");
            pstmt->setString(1, searchName);
            res = pstmt->executeQuery();

            bool found = false;
            while (res->next()) {
                cout << "\n--- COMPLETE PRODUCT DETAILS ---\n";
                cout << "Name: " << res->getString("name") << " (Brand: " << res->getString("brand_name") << ")\n";
                cout << "Stock: " << res->getInt("quantity") << " units | Price: RM " << res->getDouble("price") << "\n";
                cout << "Category: " << res->getString("category_name") << "\n";
                cout << "Supplied By: " << res->getString("company_name") << "\n";
                cout << "Location: Aisle " << res->getString("aisle_number") << "\n";
                found = true;
            }
            if (!found) cout << "Product not found.\n";
            delete res; delete pstmt;
        }
        else if (choice == 5) {
            stmt = con->createStatement();
            res = stmt->executeQuery("SELECT product_id, name, quantity, price FROM Products");
            cout << "\nID\tName\t\tQty\tPrice(RM)\n-------------------------------------------------\n";
            while (res->next()) cout << res->getInt("product_id") << "\t" << res->getString("name") << "\t" << res->getInt("quantity") << "\t" << res->getDouble("price") << "\n";
            delete res; delete stmt;
        }
    }
}


// 7. MAIN FUNCTION
int main() {
    sql::Driver* driver; sql::Connection* con; sql::Statement* stmt;

    try {
        driver = get_driver_instance();
        con = driver->connect(server, username, password);
    }
    catch (sql::SQLException e) {
        cout << "Could not connect to server: " << e.what() << endl; system("pause"); exit(1);
    }

    con->setSchema("marketdb");
    stmt = con->createStatement();

    
    stmt->execute("DROP TABLE IF EXISTS Products, Store_Aisles, Brands, Suppliers, Categories");

    // Create 5 Tables
    cout << "Initializing Database... Building 5 Relational Tables.\n";
    stmt->execute("CREATE TABLE Categories (category_id INT AUTO_INCREMENT PRIMARY KEY, category_name VARCHAR(50) NOT NULL, description VARCHAR(100))");
    stmt->execute("CREATE TABLE Suppliers (supplier_id INT AUTO_INCREMENT PRIMARY KEY, company_name VARCHAR(100), contact VARCHAR(15))");
    stmt->execute("CREATE TABLE Brands (brand_id INT AUTO_INCREMENT PRIMARY KEY, brand_name VARCHAR(50), origin VARCHAR(50))");
    stmt->execute("CREATE TABLE Store_Aisles (aisle_id INT AUTO_INCREMENT PRIMARY KEY, aisle_number VARCHAR(10), section VARCHAR(50))");
    stmt->execute("CREATE TABLE Products (product_id INT AUTO_INCREMENT PRIMARY KEY, name VARCHAR(50) NOT NULL, quantity INT, price DECIMAL(5,2), category_id INT, supplier_id INT, brand_id INT, aisle_id INT, FOREIGN KEY (category_id) REFERENCES Categories(category_id), FOREIGN KEY (supplier_id) REFERENCES Suppliers(supplier_id), FOREIGN KEY (brand_id) REFERENCES Brands(brand_id), FOREIGN KEY (aisle_id) REFERENCES Store_Aisles(aisle_id))");

    stmt->execute("INSERT INTO Categories (category_name, description) VALUES ('Beverages', 'Cold and hot drinks')");
    stmt->execute("INSERT INTO Suppliers (company_name, contact) VALUES ('F&N Malaysia', '03-1234567')");
    stmt->execute("INSERT INTO Brands (brand_name, origin) VALUES ('100 Plus', 'Malaysia')");
    stmt->execute("INSERT INTO Store_Aisles (aisle_number, section) VALUES ('A1', 'Cold Storage')");

    cout << "System is ready!\n";
    delete stmt;

    int mainChoice = 0;

    while (mainChoice != 6) {
        displayMainMenu();
        cin >> mainChoice;

        try {
            switch (mainChoice) {
            case 1: manageCategories(con); break;
            case 2: manageSuppliers(con); break;
            case 3: manageBrands(con); break;
            case 4: manageAisles(con); break;
            case 5: manageProducts(con); break;
            case 6: cout << "Exiting System... Goodbye!\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
            }
        }
        catch (sql::SQLException& e) {
            cout << "\n[System Error]: " << e.what() << endl;
        }
    }

    delete con;
    system("pause");
    return 0;
}