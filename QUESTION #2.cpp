#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <windows.h>

using namespace std;


void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}


struct Order {
    int orderID;
    string customerName;
    int itemCount;
    float pricePerItem;
};


float calculateTotal(const Order& o);
void savePriorityOrder(const Order& o, float total);
void displayPriorityOrders();


float calculateTotal(const Order& o) {
    return o.itemCount * o.pricePerItem;
}


void savePriorityOrder(const Order& o, float total) {
    ofstream file("C:\\Users\\Administrator\\CLionProjects\\ASSIGNMENT-5\\question2.txt", ios::app);

    if (!file) {
        setColor(12);
        cout << "Error opening file! "<<endl;
        setColor(7);
        return;
    }

    file << o.orderID << " | "
         << o.customerName << " | "
         << o.itemCount << " | "
         << o.pricePerItem << " | "
         << total << endl;

    file.close();
}


void displayPriorityOrders() {
    ifstream file("C:\\Users\\Administrator\\CLionProjects\\ASSIGNMENT-5\\question2.txt");

    if (!file) {
        setColor(12);
        cout << "No priority orders found!"<<endl;
        setColor(7);
        return;
    }

    setColor(14);
    cout << "===== PRIORITY ORDERS (Above 5000) ====="<<endl;
    setColor(7);

    string line;
    while (getline(file, line)) {
        setColor(13);
        cout << line << endl;
        setColor(7);
    }

    file.close();
}


int main() {

    vector<Order> orders;
    int n;

    setColor(14);
    cout << "===== ONLINE SHOPPING ORDER TRACKER ====="<<endl;
    setColor(7);

    setColor(13);
    cout << "Enter number of orders: ";
    setColor(7);
    cin >> n;

    for (int i = 0; i < n; i++) {
        Order o;

        setColor(14);
        cout << "--- Order " << i + 1 << " ---"<<endl;
        setColor(7);

        setColor(13);
        cout << "Order ID: ";
        setColor(7);
        cin >> o.orderID;
        cin.ignore();

        setColor(13);
        cout << "Customer Name: ";
        setColor(7);
        getline(cin, o.customerName);


        do {
            setColor(13);
            cout << "Number of Items: ";
            setColor(7);
            cin >> o.itemCount;

            if (o.itemCount <= 0) {
                setColor(12);
                cout << "Invalid! Must be positive. "<<endl;
                setColor(7);
            }
        } while (o.itemCount <= 0);

        do {
            setColor(13);
            cout << "Price per Item: ";
            setColor(7);
            cin >> o.pricePerItem;

            if (o.pricePerItem <= 0) {
                setColor(12);
                cout << "Invalid! Must be positive. "<<endl;
                setColor(7);
            }
        } while (o.pricePerItem <= 0);

        orders.push_back(o);

        float total = calculateTotal(o);

        setColor(14);
        cout << "Total Bill: ";
        setColor(7);
        cout << total << endl;

        if (total > 5000) {
            savePriorityOrder(o, total);
            setColor(10);
            cout << " Saved as Priority Order! "<<endl;
            setColor(7);
        }
    }

    displayPriorityOrders();

    setColor(14);
    cout << "\nProgram Finished Successfully! "<<endl;
    setColor(7);

    return 0;
}