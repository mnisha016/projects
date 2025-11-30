#include <iostream>
#include <vector>
#include <limits>
#include <iomanip>
#include <algorithm>
#include <string>
using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void sysClear() {
    cout << "\nPress ENTER to continue...";
    cin.get();
}

// receipt function
void printReceipt(const vector<int>& cart, const string items[], const float price[], int size) {
    float total = 0;
    cout << "\n--------- RECEIPT ---------\n";
    for (int i = 0; i < size; i++) {
        if (cart[i] > 0) {
            float sub = price[i] * cart[i];
            cout << items[i] << " x" << cart[i]
                 << " = ₱" << fixed << setprecision(2) << sub << endl;
            total += sub;
        }
    }
    cout << "---------------------------\n";
    cout << "TOTAL PAYMENT: ₱" << fixed << setprecision(2) << total << endl;
    cout << "Thank you for ordering! <3\n";
    cout << "---------------------------\n";
}

void printMenu(const string items[], const float price[], const int stocks[], int size) {
    cout << "\n========== MENU ==========\n";
    for (int i = 0; i < size; i++) {
        cout << setw(2) << i+1 << ".) " << left << setw(26) << items[i]
             << " - ₱" << right << fixed << setprecision(2) << setw(6) << price[i]
             << "  (Stock: " << stocks[i] << ")\n";
    }
    cout << "=========================\n";
}

void viewCart(const vector<int>& cart, const string items[], const float price[], int size) {
    float total = 0;
    bool empty = true;

    cout << "\n======= YOUR CART =======\n";
    for (int i = 0; i < size; i++) {
        if (cart[i] > 0) {
            empty = false;
            float sub = cart[i] * price[i];
            cout << i+1 << ".) " << items[i] << " x" << cart[i]
                 << "  = ₱" << fixed << setprecision(2) << sub << endl;
            total += sub;
        }
    }

    if (empty) {
        cout << "🛒 Your cart is empty!\n";
    } else {
        cout << "------------------------\n";
        cout << "TOTAL: ₱" << fixed << setprecision(2) << total << endl;
    }
    cout << "=======================\n";
}


int getIntegerInput() {
    int value;
    while (!(cin >> value)) {
        cout << "Invalid input! Enter a number: ";
        clearInput();
    }
    clearInput();
    return value;
}

int main() {
    const int size = 18;

    string items[size] = {
        "Classic Tonkotsu Ramen", "Shoyu Ramen", "Miso Ramen",
        "Creamy Tonkotsu Ramen", "Chicken Ramen", "Spicy Ramen",
        "Yakisoba", "Gyouza", "Tonkatsu", "Karaage", "Rice",
        "Octobits", "Crabits", "Cheesebomb",
        "Red Iced Tea", "Soju", "Coke", "Royal"
    };

    float price[size] = {
        175,185,185,185,168,180,
        95,65,55,65,15,
        60,60,65,
        25,80,30,30
    };

    int stocks[size] = {10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10};
    vector<int> cart(size, 0);

    int choice, itemNum, qty;
    char again;

    do {
        cout << "\n ==== WELCOME TO NEKONOODLE HOUSE ====\n";
        cout << "1.) View Menu\n";
        cout << "2.) Order Item\n";
        cout << "3.) View Cart\n";
        cout << "4.) Proceed to Payment\n";
        cout << "5.) Remove Item from Cart\n";
        cout << "6.) Exit\n";
        cout << "Enter choice: ";
        choice = getIntegerInput();

        switch(choice) {

            case 1:
                printMenu(items, price, stocks, size);
                sysClear();
                break;

            case 2:
                printMenu(items, price, stocks, size);
                cout << "\nEnter item number to order: ";
                itemNum = getIntegerInput();
                if (itemNum < 1 || itemNum > size) {
                    cout << "❌ Invalid item!\n";
                    sysClear();
                    break;
                }

                cout << "Enter quantity: ";
                qty = getIntegerInput();
                if (qty <= 0) {
                    cout << "❌ Invalid quantity!\n";
                }
                else if (stocks[itemNum - 1] >= qty) {
                    cart[itemNum - 1] += qty;
                    stocks[itemNum - 1] -= qty;
                    cout << "✅ Added to cart!\n";
                }
                else {
                    cout << "⚠ Not enough stock (" << stocks[itemNum - 1] << " left)\n";
                }
                sysClear();
                break;

            case 3:
                viewCart(cart, items, price, size);
                sysClear();
                break;

            case 4:
                if (all_of(cart.begin(), cart.end(), [](int i){ return i == 0; })) {
                    cout << "\n⚠ Cart empty, cannot checkout\n";
                    sysClear();
                    break;
                }

                viewCart(cart, items, price, size);
                cout << "\nProceed with payment? (y/n): ";
                cin >> again;
                clearInput();

                if (again == 'y' || again == 'Y') {
                    printReceipt(cart, items, price, size);
                    return 0;
                }
                break;

            case 5:
                viewCart(cart, items, price, size);
                cout << "\nEnter item number to remove: ";
                itemNum = getIntegerInput();

                if (itemNum < 1 || itemNum > size || cart[itemNum - 1] == 0) {
                    cout << "❌ Item not in cart!\n";
                } else {
                    cout << "Enter quantity to remove: ";
                    qty = getIntegerInput();
                    if (qty <= 0) cout << "❌ Invalid qty!\n";
                    else if (qty <= cart[itemNum - 1]) {
                        cart[itemNum - 1] -= qty;
                        stocks[itemNum - 1] += qty;
                        cout << "✅ Removed!\n";
                    } else {
                        cout << "⚠ Cannot remove more than in cart!\n";
                    }
                }
                sysClear();
                break;

            case 6:
                cout << "\n👋 Ja ane! Visit again!\n";
                return 0;

            default:
                cout << "❌ Invalid choice!\n";
                sysClear();
        }

        cout << "\nContinue? (y/n): ";
        cin >> again;
        clearInput();

    } while (again == 'y' || again == 'Y');

    cout << "\nExiting... Thank you! ฅ^•ﻌ•^ฅ\n";
    return 0;
}
