#include <iostream>
#include <iomanip>
using namespace std;

class Item {
public:
    string name;
    string category;
    int code;
    double price;
    int stock;

    Item(string n = "", string cat = "", int c = 0, double p = 0.0, int s = 0)
        : name(n), category(cat), code(c), price(p), stock(s) {}
};

const int ITEM_COUNT = 8; 

void displayMenu(Item items[], int size) {
    cout << "\n Vending Machine Menu:\n";
    cout << left << setw(6) << "Code" << setw(20) << "Item" << setw(15)
         << "Category" << setw(8) << "Price" << "Stock\n";
    for (int i = 0; i < size; i++) {
        cout << left << setw(6) << items[i].code
             << setw(20) << items[i].name
             << setw(15) << items[i].category
             << "£" << setw(7) << fixed << setprecision(2) << items[i].price
             << items[i].stock << endl;
    }
}

Item* findItem(Item items[], int size, int code) {
    for (int i = 0; i < size; i++) {
        if (items[i].code == code) return &items[i];
    }
    return nullptr;
}

int main() {
    Item items[ITEM_COUNT] = {
        Item("Coffee", "Hot Drink", 101, 1.50, 5),
        Item("Tea", "Hot Drink", 102, 1.20, 5),
        Item("Cola", "Cold Drink", 201, 1.00, 5),
        Item("Water", "Cold Drink", 202, 0.80, 5),
        Item("Biscuits", "Snack", 301, 1.00, 5),
        Item("Chocolate", "Snack", 302, 1.30, 5),
        Item("Ham & Cheese Sandwich", "Sandwich", 401, 2.00, 5),
        Item("Combo Meal", "Meal Deal", 999, 4.00, 5)
    };

    double moneyInserted;
    int code;

    displayMenu(items, ITEM_COUNT);

    cout << "\n Insert money: £";
    cin >> moneyInserted;

    cout << " Enter item code: ";
    cin >> code;

    Item* selected = findItem(items, ITEM_COUNT, code);

    if (selected == nullptr) {
        cout << " Invalid code. No item dispensed.\n";
    } else if (selected->stock <= 0) {
        cout << " Sorry, " << selected->name << " is out of stock.\n";
    } else if (moneyInserted < selected->price) {
        cout << " Insufficient funds. " << selected->name
             << " costs £" << selected->price << ".\n";
    } else {
        selected->stock--;
        double change = moneyInserted - selected->price;
        cout << " Dispensing " << selected->name << "...\n";
        cout << " Change returned: £" << fixed << setprecision(2) << change << endl;

        if (selected->name == "Coffee") {
            cout << " Would you like some Biscuits with your Coffee next time?\n";
        } else if (selected->name == "Combo Meal") {
            cout << " Enjoy your Combo Meal: a drink, a Ham & Cheese Sandwich, and Biscuits!\n";
        }
    }

    return 0;
}

