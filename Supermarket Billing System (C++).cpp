#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>   // for system()
#include <limits>    // for cin.ignore
using namespace std;

class Bill {
private:
    string Item;
    int Rate, Quantity;

public:
    Bill() : Item(""), Rate(0), Quantity(0) {}

    void setItem(const string &item) { Item = item; }
    void setRate(int rate) { Rate = rate; }
    void setQuant(int quant) { Quantity = quant; }

    string getItem() const { return Item; }
    int getRate() const { return Rate; }
    int getQuant() const { return Quantity; }
};

// Utility: clear screen (portable)
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Add new items to inventory
void addItem(Bill &b) {
    bool close = false;
    while (!close) {
        int choice;
        cout << "\t1. Add Item\n";
        cout << "\t2. Back to Main Menu\n";
        cout << "\tEnter Choice: ";
        cin >> choice;

        if (choice == 1) {
            clearScreen();
            string item;
            int rate, quant;

            cout << "\tEnter Item Name: ";
            cin >> item;
            b.setItem(item);

            cout << "\tEnter Rate Of Item: ";
            cin >> rate;
            b.setRate(rate);

            cout << "\tEnter Quantity Of Item: ";
            cin >> quant;
            b.setQuant(quant);

            ofstream out("Bill.txt", ios::app);
            if (!out) {
                cout << "\tError: File Can't Open!\n";
            } else {
                out << b.getItem() << " : " << b.getRate() << " : " << b.getQuant() << "\n";
                cout << "\tItem Added Successfully\n";
            }
            out.close();
        } else if (choice == 2) {
            clearScreen();
            close = true;
            cout << "\tBack To Main Menu!\n";
        }
    }
}

// Process billing
void printBill() {
    clearScreen();
    int total = 0;
    bool close = false;

    while (!close) {
        int choice;
        cout << "\t1. Add to Bill\n";
        cout << "\t2. Close Session\n";
        cout << "\tEnter Choice: ";
        cin >> choice;

        if (choice == 1) {
            string item;
            int quant;
            cout << "\tEnter Item: ";
            cin >> item;
            cout << "\tEnter Quantity: ";
            cin >> quant;

            ifstream in("Bill.txt");
            ofstream out("Bill_Temp.txt");
            string line;
            bool found = false;

            while (getline(in, line)) {
                stringstream ss(line);
                string itemName;
                int itemRate, itemQuant;
                char colon;

                if (ss >> itemName >> colon >> itemRate >> colon >> itemQuant) {
                    if (item == itemName) {
                        found = true;
                        if (quant <= itemQuant) {
                            int amount = itemRate * quant;
                            cout << "\n\tItem | Rate | Quantity | Amount\n";
                            cout << "\t" << itemName << " | " << itemRate
                                 << " | " << quant << " | " << amount << "\n";
                            int newQuant = itemQuant - quant;
                            total += amount;

                            out << itemName << " : " << itemRate << " : " << newQuant << "\n";
                        } else {
                            cout << "\tSorry, not enough stock of " << item << "!\n";
                            out << line << "\n";
                        }
                    } else {
                        out << line << "\n";
                    }
                }
            }

            if (!found) {
                cout << "\tItem Not Available!\n";
            }

            out.close();
            in.close();

            remove("Bill.txt");
            rename("Bill_Temp.txt", "Bill.txt");
        } else if (choice == 2) {
            close = true;
            cout << "\tClosing Session...\n";
        }
    }

    clearScreen();
    cout << "\n\n\tTotal Bill ----------------- : " << total << "\n\n";
    cout << "\tThanks For Shopping!\n";
}

// Main menu
int main() {
    Bill b;
    bool exit = false;

    while (!exit) {
        clearScreen();
        int val;

        cout << "\tWelcome To Super Market Billing System\n";
        cout << "\t**************************************\n";
        cout << "\t1. Add Item\n";
        cout << "\t2. Print Bill\n";
        cout << "\t3. Exit\n";
        cout << "\tEnter Choice: ";
        cin >> val;

        switch (val) {
            case 1:
                clearScreen();
                addItem(b);
                break;

            case 2:
                printBill();
                break;

            case 3:
                clearScreen();
                exit = true;
                cout << "\tGood Luck!\n";
                break;

            default:
                cout << "\tInvalid Choice! Try Again.\n";
                break;
        }
    }
    return 0;
}
