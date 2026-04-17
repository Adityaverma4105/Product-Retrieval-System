#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
using namespace std;

// ---------------- PRODUCT CLASS ----------------
class Product {
public:
    int id;
    string name, category;
    float price, rating;

    void input() {
        cout << "Enter Product ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Category: ";
        getline(cin, category);

        cout << "Enter Price: ";
        cin >> price;

        cout << "Enter Rating (1-5): ";
        cin >> rating;
    }

    void display() const {
        cout << "\nID: " << id
             << "\nName: " << name
             << "\nCategory: " << category
             << "\nPrice: ₹" << price
             << "\nRating: " << rating << "⭐\n";
    }
};

// ---------------- SYSTEM CLASS ----------------
class ProductSystem {
private:
    vector<Product> products;

public:

    // Seed default products when file data is unavailable
    void seedDefaultProducts() {
        products = {
            {1, "Laptop Pro 15", "Electronics", 1499.99f, 4.8f},
            {2, "Smartphone Max", "Electronics", 999.99f, 4.7f},
            {3, "Wireless Earbuds", "Electronics", 129.99f, 4.3f},
            {4, "4K Smart TV", "Electronics", 799.99f, 4.5f},
            {5, "Bluetooth Speaker", "Electronics", 89.99f, 4.4f},
            {6, "Gaming Mouse", "Electronics", 59.99f, 4.6f},
            {7, "Mechanical Keyboard", "Electronics", 119.99f, 4.7f},
            {8, "Portable SSD", "Electronics", 149.99f, 4.8f},
            {9, "Noise Cancel Headphones", "Electronics", 249.99f, 4.6f},
            {10, "Action Camera", "Electronics", 329.99f, 4.3f},
            {11, "Espresso Machine", "Home", 249.99f, 4.5f},
            {12, "Air Fryer", "Home", 129.99f, 4.4f},
            {13, "Robot Vacuum", "Home", 399.99f, 4.2f},
            {14, "Memory Foam Pillow", "Home", 39.99f, 4.7f},
            {15, "Bedding Set", "Home", 89.99f, 4.6f},
            {16, "LED Desk Lamp", "Home", 29.99f, 4.5f},
            {17, "Smart Thermostat", "Home", 199.99f, 4.3f},
            {18, "Pressure Cooker", "Home", 99.99f, 4.4f},
            {19, "Standing Desk", "Home", 299.99f, 4.1f},
            {20, "Home Security Camera", "Home", 79.99f, 4.2f},
            {21, "Moisturizing Cream", "Beauty", 24.99f, 4.6f},
            {22, "Sunscreen", "Beauty", 14.99f, 4.5f},
            {23, "Hair Dryer", "Beauty", 49.99f, 4.4f},
            {24, "Makeup Kit", "Beauty", 59.99f, 4.3f},
            {25, "Skin Cleanser", "Beauty", 19.99f, 4.7f},
            {26, "Fragrance Set", "Beauty", 39.99f, 4.2f},
            {27, "Nail Care Kit", "Beauty", 17.99f, 4.4f},
            {28, "Face Serum", "Beauty", 29.99f, 4.5f},
            {29, "Electric Toothbrush", "Health", 39.99f, 4.6f},
            {30, "Fitness Tracker", "Health", 69.99f, 4.2f},
            {31, "Yoga Mat", "Sports", 24.99f, 4.7f},
            {32, "Running Shoes", "Fashion", 129.99f, 4.1f},
            {33, "Water Bottle", "Sports", 19.99f, 4.6f},
            {34, "Camping Tent", "Sports", 149.99f, 4.3f},
            {35, "Hiking Backpack", "Sports", 89.99f, 4.5f},
            {36, "Dumbbell Set", "Sports", 79.99f, 4.4f},
            {37, "Football", "Sports", 29.99f, 4.2f},
            {38, "Basketball", "Sports", 24.99f, 4.3f},
            {39, "Tennis Racket", "Sports", 69.99f, 4.0f},
            {40, "Kids Puzzle", "Toys", 14.99f, 4.5f},
            {41, "Building Blocks", "Toys", 34.99f, 4.7f},
            {42, "Educational Tablet", "Toys", 99.99f, 4.1f},
            {43, "Remote Car", "Toys", 49.99f, 4.4f},
            {44, "Dollhouse", "Toys", 79.99f, 4.3f},
            {45, "Board Game", "Toys", 29.99f, 4.6f},
            {46, "Art Set", "Toys", 19.99f, 4.5f},
            {47, "Plush Toy", "Kids", 12.99f, 4.8f},
            {48, "Children's Book", "Books", 9.99f, 4.9f},
            {49, "Novel Bestseller", "Books", 14.99f, 4.7f},
            {50, "Cookbook", "Books", 19.99f, 4.5f},
            {51, "Travel Guide", "Books", 18.99f, 4.4f},
            {52, "Mystery Thriller", "Books", 13.99f, 4.6f},
            {53, "Science Journal", "Books", 21.99f, 4.3f},
            {54, "History Book", "Books", 17.99f, 4.2f},
            {55, "Language Course", "Books", 25.99f, 4.1f},
            {56, "Car Charger", "Automotive", 15.99f, 4.4f},
            {57, "Jump Starter", "Automotive", 79.99f, 4.5f},
            {58, "Car Vacuum", "Automotive", 49.99f, 4.3f},
            {59, "Roof Rack", "Automotive", 129.99f, 4.0f},
            {60, "Tire Inflator", "Automotive", 39.99f, 4.2f},
            {61, "Engine Oil", "Automotive", 24.99f, 4.0f},
            {62, "Travel Mug", "Outdoor", 19.99f, 4.6f},
            {63, "Patio Heater", "Outdoor", 149.99f, 4.1f},
            {64, "Garden Tool Set", "Garden", 69.99f, 4.3f},
            {65, "Plant Grow Light", "Garden", 39.99f, 4.4f},
            {66, "Lawn Mower", "Garden", 249.99f, 4.0f},
            {67, "Bird Feeder", "Garden", 24.99f, 4.5f},
            {68, "Herb Planter", "Garden", 29.99f, 4.7f},
            {69, "Pet Bed", "Pet Supplies", 34.99f, 4.4f},
            {70, "Cat Food", "Pet Supplies", 19.99f, 4.5f},
            {71, "Dog Leash", "Pet Supplies", 14.99f, 4.6f},
            {72, "Aquarium Kit", "Pet Supplies", 59.99f, 4.2f},
            {73, "Dog Toy", "Pet Supplies", 12.99f, 4.8f},
            {74, "Pet Grooming Kit", "Pet Supplies", 21.99f, 4.3f},
            {75, "Office Chair", "Office", 149.99f, 4.1f},
            {76, "Monitor Stand", "Office", 39.99f, 4.5f},
            {77, "Wireless Mouse", "Office", 29.99f, 4.6f},
            {78, "Notebook Set", "Office", 12.99f, 4.4f},
            {79, "Desk Organizer", "Office", 19.99f, 4.7f},
            {80, "Printer Ink", "Office", 24.99f, 4.0f},
            {81, "Backpack", "Fashion", 59.99f, 4.4f},
            {82, "Sunglasses", "Fashion", 49.99f, 4.3f},
            {83, "Leather Wallet", "Fashion", 39.99f, 4.6f},
            {84, "Casual Shirt", "Fashion", 29.99f, 4.2f},
            {85, "Jeans", "Fashion", 49.99f, 4.1f},
            {86, "Sport Jacket", "Fashion", 89.99f, 4.0f},
            {87, "Running Shorts", "Fashion", 24.99f, 4.5f},
            {88, "Smartwatch", "Electronics", 199.99f, 4.2f},
            {89, "Drone Camera", "Electronics", 349.99f, 4.1f},
            {90, "Portable Charger", "Electronics", 39.99f, 4.7f},
            {91, "VR Headset", "Electronics", 299.99f, 4.0f},
            {92, "Smart Light Bulb", "Home", 14.99f, 4.3f},
            {93, "Electric Kettle", "Home", 34.99f, 4.2f},
            {94, "Cotton Towels", "Home", 24.99f, 4.6f},
            {95, "BBQ Grill", "Outdoor", 199.99f, 4.3f},
            {96, "Camping Hammock", "Outdoor", 34.99f, 4.4f},
            {97, "Fitness Ball", "Sports", 19.99f, 4.5f},
            {98, "Digital Scale", "Health", 29.99f, 4.1f},
            {99, "First Aid Kit", "Health", 14.99f, 4.8f},
            {100, "Waterproof Smartwatch Pro", "Electronics", 129.00f, 4.6f}
        };
    }

    // Load Data from File
    void loadFromFile() {
        ifstream file("products.txt");
        if (!file) {
            seedDefaultProducts();
            return;
        }

        products.clear();
        Product p;

        while (file >> p.id) {
            file.ignore();
            getline(file, p.name, ',');
            getline(file, p.category, ',');
            file >> p.price;
            file.ignore();
            file >> p.rating;

            products.push_back(p);
        }
        file.close();

        if (products.empty())
            seedDefaultProducts();
    }

    // Save Data
    void saveToFile() {
        ofstream file("products.txt");

        for (auto &p : products) {
            file << p.id << "," << p.name << "," << p.category
                 << "," << p.price << "," << p.rating << endl;
        }

        file.close();
        cout << "✅ Data Saved Successfully!\n";
    }

    // Add Product
    void addProduct() {
        Product p;
        p.input();
        products.push_back(p);
        cout << "✅ Product Added!\n";
    }

    // Display All
    void displayAll() {
        if (products.empty()) {
            cout << "⚠ No Products Available!\n";
            return;
        }

        for (const auto &p : products)
            p.display();
    }

    // Search by Name
    void searchByName(string key) {
        bool found = false;

        for (const auto &p : products) {
            if (p.name.find(key) != string::npos) {
                p.display();
                found = true;
            }
        }

        if (!found)
            cout << "❌ No Product Found!\n";
    }

    // Search by Category
    void searchByCategory(string cat) {
        bool found = false;

        for (const auto &p : products) {
            if (p.category == cat) {
                p.display();
                found = true;
            }
        }

        if (!found)
            cout << "❌ No Product Found!\n";
    }

    // Filter by Price
    void filterByPrice(float min, float max) {
        bool found = false;

        for (const auto &p : products) {
            if (p.price >= min && p.price <= max) {
                p.display();
                found = true;
            }
        }

        if (!found)
            cout << "❌ No Product Found!\n";
    }

    // Sort by Price
    void sortByPrice() {
        sort(products.begin(), products.end(),
             [](Product a, Product b) {
                 return a.price < b.price;
             });

        cout << "📊 Sorted by Price!\n";
    }

    // Sort by Rating
    void sortByRating() {
        sort(products.begin(), products.end(),
             [](Product a, Product b) {
                 return a.rating > b.rating;
             });

        cout << "⭐ Sorted by Rating!\n";
    }

    // Delete Product
    void deleteProduct(int id) {
        auto it = remove_if(products.begin(), products.end(),
                            [id](Product p) { return p.id == id; });

        if (it != products.end()) {
            products.erase(it, products.end());
            cout << "🗑 Product Deleted!\n";
        } else {
            cout << "❌ Product Not Found!\n";
        }
    }
};

// ---------------- MAIN FUNCTION ----------------
int main() {
    ProductSystem system;
    system.loadFromFile();

    int choice;

    do {
        cout << "\n====== PRODUCT RETRIEVAL SYSTEM ======\n";
        cout << "1. Add Product\n";
        cout << "2. Display All\n";
        cout << "3. Search by Name\n";
        cout << "4. Search by Category\n";
        cout << "5. Filter by Price\n";
        cout << "6. Sort by Price\n";
        cout << "7. Sort by Rating\n";
        cout << "8. Delete Product\n";
        cout << "9. Save Data\n";
        cout << "0. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            system.addProduct();
            break;

        case 2:
            system.displayAll();
            break;

        case 3: {
            string name;
            cin.ignore();
            cout << "Enter Name: ";
            getline(cin, name);
            system.searchByName(name);
            break;
        }

        case 4: {
            string cat;
            cin.ignore();
            cout << "Enter Category: ";
            getline(cin, cat);
            system.searchByCategory(cat);
            break;
        }

        case 5: {
            float min, max;
            cout << "Enter Min & Max Price: ";
            cin >> min >> max;
            system.filterByPrice(min, max);
            break;
        }

        case 6:
            system.sortByPrice();
            break;

        case 7:
            system.sortByRating();
            break;

        case 8: {
            int id;
            cout << "Enter Product ID: ";
            cin >> id;
            system.deleteProduct(id);
            break;
        }

        case 9:
            system.saveToFile();
            break;
        }

    } while (choice != 0);

    cout << "👋 Exiting Program...\n";
    return 0;
}