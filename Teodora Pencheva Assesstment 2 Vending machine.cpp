#include <iostream>
#include <vector>
#include <iomanip>
#include <map>

using namespace std;

// Define an Item class to represent each vending machine item
class Item {
public:
    string name;
    string category;
    double price;
    int stock;
    string code;

    Item(string n, string c, double p, int s, string cd)
        : name(n), category(c), price(p), stock(s), code(cd) {}
};

// Define a VendingMachine class to manage items and user interaction
class VendingMachine {
private:
    vector<Item> items;

public:
    // Constructor to initialize the vending machine with items
    VendingMachine() {
        items.push_back(Item("Coca Cola", "Drinks", 1.50, 5, "D1"));
        items.push_back(Item("Pepsi", "Drinks", 1.40, 3, "D2"));
        items.push_back(Item("Snickers", "Chocolate", 1.00, 2, "C1"));
        items.push_back(Item("KitKat", "Chocolate", 1.20, 4, "C2"));
        items.push_back(Item("Coffee", "Hot Drinks", 1.80, 3, "H1"));
        items.push_back(Item("Tea", "Hot Drinks", 1.50, 2, "H2"));
        items.push_back(Item("Biscuits", "Snacks", 0.80, 5, "S1"));
    }

    // Display the menu grouped by category
    void displayMenu() {
        cout << "\n=== Vending Machine Menu ===\n";
        map<string, vector<Item>> categorized;

        // Group items by category
        for (const auto& item : items) {
            categorized[item.category].push_back(item);
        }

        for (const auto& cat : categorized) {
            cout << "\n-- " << cat.first << " --\n";
            for (const auto& item : cat.second) {
                cout << item.code << " - " << item.name
                     << " (£" << fixed << setprecision(2) << item.price << ") ";
                cout << (item.stock > 0 ? "" : "[OUT OF STOCK]") << endl;
            }
        }
    }

    // Find item by code
    Item* getItemByCode(string code) {
        for (auto& item : items) {
            if (item.code == code) {
                return &item;
            }
        }
        return nullptr;
    }

    // Handle purchase process
    void purchaseItem() {
        string code;
        cout << "\nEnter item code to purchase: ";
        cin >> code;

        Item* selectedItem = getItemByCode(code);

        // Validate item code
        if (!selectedItem) {
            cout << "Invalid code. Please try again.\n";
            return;
        }

        // Check if the item is in stock
        if (selectedItem->stock <= 0) {
            cout << "Sorry, " << selectedItem->name << " is out of stock.\n";
            return;
        }

        double moneyInserted;
        cout << "Enter amount of money (in pounds): £";
        cin >> moneyInserted;

        // Validate input
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Transaction cancelled.\n";
            return;
        }

        // Check if enough money was inserted
        if (moneyInserted < selectedItem->price) {
            cout << "Insufficient funds. " << selectedItem->name
                 << " costs £" << selectedItem->price << "\n";
            return;
        }

        // Update stock
        selectedItem->stock--;

        // Calculate and return change
        double change = moneyInserted - selectedItem->price;

        cout << "\nDispensing " << selectedItem->name << "...\n";
        cout << "Change returned: £" << fixed << setprecision(2) << change << "\n";

        // Suggest additional items
        suggestItem(selectedItem->category);
    }

    // Suggest related items (e.g., snacks with hot drinks)
    void suggestItem(const string& category) {
        cout << "\nYou might also like:\n";

        // Suggest biscuits if user buys a hot drink
        if (category == "Hot Drinks") {
            for (const auto& item : items) {
                if (item.category == "Snacks" && item.stock > 0) {
                    cout << "- " << item.name << " (£" << item.price << ") ["
                         << item.code << "]\n";
                }
            }
        }
    }
};

int main() {
    VendingMachine vm;
    char choice;

    cout << "Welcome to the Virtual Vending Machine!\n";

    do {
        vm.displayMenu();
        vm.purchaseItem();
        cout << "\nWould you like to buy another item? (y/n): ";
        cin >> choice;
    } while (choice == 'y' || choice == 'Y');

    cout << "\nThank you for using the Vending Machine. Have a great day!\n";
    return 0;
}