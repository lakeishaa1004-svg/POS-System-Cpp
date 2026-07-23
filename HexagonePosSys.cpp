
#include <iostream>
#include <string>
#include <ctime>   // Reference: https://en.cppreference.com/w/cpp/chrono/c/localtime
#include <fstream> //Reference: https://cplusplus.com/doc/tutorial/files/
using namespace std;

// constants
const int MAX_CUSTOMERS = 100;
const int MAX_PURCHASES = 10;

// structures
struct Customer {
    string name = "";
    string phoneNum = "";
    string emailAdd = "";
    int purchasedItemIndexes[MAX_PURCHASES] = { 0 };
    int purchasesCount = 0;
};

struct Items {
    string itemName = "";
    int quantity = 0;
    double itemPrice = 0.0;
};

struct Transaction {
    int purchaseId = 0;
    Customer cust;
    Items item[MAX_PURCHASES];
    int itemCount = 0;
    double total = 0.0;
    int day = 0;
    int month = 0;
    int year = 0;
};

struct AvailableItem {
    string itemName = "";
    double itemPrice = 0.0;
};

// global arrays must put after const
Customer custList[MAX_CUSTOMERS];
int custCount = 0;

Transaction transactions[MAX_CUSTOMERS];
int transactionCount = 0;

AvailableItem storeItems[] = {
    {"Hammer", 25.99},
    {"Nails (per box)", 10.99},
    {"Screwdriver", 15.99},
    {"Wrench", 30.99},
    {"Pliers", 20.99},
    {"Measuring Tape", 18.99},
    {"Saw", 40.99},
    {"Drill Machine", 150.99},
    {"Sandpaper (per sheet)", 5.99},
    {"Paint Brush", 12.99}
};

int storeItemCount = sizeof(storeItems) / sizeof(storeItems[0]);

int generatePurchaseId() {
    static int idCounter = 1;
    return idCounter++;
}

// to save transactions file

// references:https://www.w3schools.com/cpp/cpp_functions.asp 
void saveTransToFile(Transaction t) {
    ofstream file("sales.txt", ios::app);
    if (file.is_open()) {
        file << t.purchaseId << " " << t.day << " " << t.month << " " << t.year << " " << t.total << endl;
        file.close();
    }
}

// add customer and purchase
void addCustAndPurchase() {
    if (custCount >= MAX_CUSTOMERS) {
        cout << "Maximum number of customers reached!\n" << endl;
        return;
    }

    Customer c;
    char more = 'y';
    cin.ignore();

    cout << "Enter Customer Name: ";
    getline(cin, c.name);
    cout << "Enter Phone Number: ";
    getline(cin, c.phoneNum);
    cout << "Enter Email Address: ";
    getline(cin, c.emailAdd);

    do {
        cout << "\nHexagone Available Items:\n" << endl;
        for (int i = 0; i < storeItemCount; i++) {
            cout << i + 1 << ". " << storeItems[i].itemName << " - RM" << storeItems[i].itemPrice << endl;
        }

        int choice;
        cout << "\nEnter Item Number: ";
        cin >> choice;

        if (choice < 1 || choice > storeItemCount) {
            cout << "Invalid Item Number. Please try again.\n" << endl;
            cin.ignore();
            continue;
        }

        if (c.purchasesCount >= MAX_PURCHASES) {
            cout << "Maximum purchase limit reached.\n" << endl;
            cin.ignore();
            break;
        }

        c.purchasedItemIndexes[c.purchasesCount++] = choice - 1;

        cout << "Add More Items? (Y/N): ";
        cin >> more;
        cin.ignore();

    } while ((more == 'y' || more == 'Y') && c.purchasesCount < MAX_PURCHASES);

    // create transaction
    Transaction t;
    t.purchaseId = generatePurchaseId();
    t.cust = c;

    // Reference: Used for getting system date/time — https://en.cppreference.com/w/cpp/chrono/c/localtime
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    t.day = ltm.tm_mday;
    t.month = 1 + ltm.tm_mon;
    t.year = 1900 + ltm.tm_year;

    for (int i = 0; i < c.purchasesCount; i++) {
        int index = c.purchasedItemIndexes[i];
        Items item;
        item.itemName = storeItems[index].itemName;
        item.itemPrice = storeItems[index].itemPrice;

        while (true) {
            cout << "Enter Item Quantity: " << item.itemName << ": ";
            cin >> item.quantity;

            if (cin.fail() || item.quantity <= 0) {
                cin.clear();
                // Reference: Ensures input stream is cleared before taking next line input
                // Source: https://stackoverflow.com/questions/257091/how-do-i-flush-the-cin-buffer
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid quantity. Please enter a valid number:\n" << endl;
            }
            else {
                cin.ignore();
                break;
            }
        }

        t.item[t.itemCount++] = item;
        t.total += item.quantity * item.itemPrice;
    }

    custList[custCount++] = c;
    transactions[transactionCount++] = t;

    saveTransToFile(t);

    cout << "\nCustomer and Purchase has been recorded successfully!" << endl;
    cout << "Generated Purchase ID: " << t.purchaseId << "\n" << endl;
}

// find transaction by ID
Transaction* findTransactionById(int id) {
    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i].purchaseId == id) {
            return &transactions[i];
        }
    }
    return nullptr;
}

// generate bill
void generateBill() {
    if (transactionCount == 0) {
        cout << "No transactions found.\n" << endl;
        return;
    }

    int id;
    cout << "Enter Purchased ID for billing: ";
    cin >> id;
    cin.ignore();

    Transaction* t = findTransactionById(id);
    if (!t) {
        cout << "Purchase not found. Please try again.\n" << endl;
        return;
    }

    cout << "\n===== HEXAGONE HARDWARE =====\n";
    cout << "Bill For: " << t->cust.name << endl;
    cout << "Phone: " << t->cust.phoneNum << endl;
    cout << "Email: " << t->cust.emailAdd << endl;
    cout << "Purchase ID: " << t->purchaseId << "\n" << endl;

    for (int i = 0; i < t->itemCount; i++) {
        cout << t->item[i].itemName << " x " << t->item[i].quantity
            << " = RM" << t->item[i].quantity * t->item[i].itemPrice << endl;
    }

    cout << "\nTotal Amount: RM" << t->total << "\n" << endl;
    cout << "Thank you for shopping with Hexagone!\n" << endl;
}

// sales report
void generateSalesReports() {
    double dailyTotal = 0, monthlyTotal = 0;

    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    int today = ltm.tm_mday;
    int thisMonth = 1 + ltm.tm_mon;
    int thisYear = 1900 + ltm.tm_year;

    ifstream file("sales.txt");
    if (!file.is_open()) {
        cout << "No sales data found.\n" << endl;
        return;
    }

    int id, day, month, year;
    double total;

    while (file >> id >> day >> month >> year >> total) {
        if (day == today && month == thisMonth && year == thisYear) {
            dailyTotal += total;
        }
        if (month == thisMonth && year == thisYear) {
            monthlyTotal += total;
        }
    }

    file.close();

    cout << "\n===== HEXAGONE SALES REPORT =====\n" << endl;
    cout << "Today's Total Sales: RM" << dailyTotal << endl;
    cout << "This Month's Total Sales: RM" << monthlyTotal << endl;
}

// reset monthly sales
void resetMonthSales() {

    // Reference: Writing transaction records to a text file  https://cplusplus.com/doc/tutorial/files/
    ofstream file("sales.txt", ios::trunc);
    if (file.is_open()) {
        file.close();
        cout << "HEXAGONE MONTHLY SALES DATA HAS BEEN RESET.\n" << endl;
    }
    else {
        cout << "Reset failed!\n" << endl;
    }
}

// main
int main() {
    int choice;
    do {
        cout << "\n===== HEXAGONE HARDWARE POS =====\n" << endl;
        cout << "1. Add Customer & Purchase" << endl;
        cout << "2. Generate Bill" << endl;
        cout << "3. Sales Report" << endl;
        cout << "4. Reset Monthly Sales" << endl;
        cout << "5. Exit" << endl;
        cout << "\nPick an option: ";
        cin >> choice;
       

        switch (choice) {
        case 1: addCustAndPurchase();
            break;
        case 2: generateBill();
            break;
        case 3: generateSalesReports(); 
            break;
        case 4: resetMonthSales(); 
            break;
        case 5: cout << "Exiting...\n";
            break;
        default: cout << "Invalid Option.\n"; 
          
          
        }

    } while (choice != 5);

    return 0;
}
