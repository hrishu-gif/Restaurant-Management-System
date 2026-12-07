#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
using namespace std;

// Asks for a number again and again until the user types a valid one
double getNum(string msg) {
    double x; cout << msg;
    while (!(cin >> x)) { cin.clear(); cin.ignore(1000, '\n'); cout << "Enter a number: "; }
    return x;
}
int getInt(string msg) { return getNum(msg); }

class Bill {
    double subtotal, charge;                 // private: hidden from outside
    vector<string> items;
public:
    Bill(double s = 0, double c = 10) { subtotal = s; charge = c; }   // constructor
    Bill* addItem(string name, double price) {
        if (price < 0) throw invalid_argument("Price cannot be negative!");
        items.push_back(name); subtotal += price;
        return this;                         // "this" = the current bill
    }
    double total() { return subtotal + subtotal * charge / 100; }
    void show() {
        cout << "\n--- BILL ---\n";
        for (string i : items) cout << i << endl;
        cout << "Subtotal: " << subtotal << "\nService charge: " << charge << "%\nTotal: Rs. " << total() << endl;
    }
    Bill operator+(Bill o) {                 // bill1 + bill2 = merge
        Bill r(subtotal + o.subtotal, charge);
        r.items = items;
        for (string i : o.items) r.items.push_back(i);
        return r;
    }
    Bill operator/(int n) {                  // bill / 3 = split
        if (n <= 0) throw invalid_argument("People must be more than 0!");
        return Bill(subtotal / n, charge);
    }
};

struct Reservation { int table; string name; int people, start, end; };

class Restaurant {
public:
    int seats[6] = {0, 2, 4, 4, 6, 6};       // seats[1] = seats at table 1
    vector<Reservation> res;
    Bill bills[6];
    bool ordered[6] = {};

    Bill getBill(int t) {                    // find the bill of table t
        if (t < 1 || t > 5) throw runtime_error("Table does not exist!");
        if (!ordered[t]) throw runtime_error("No bill for this table!");
        return bills[t];
    }
    void reserve() {
        int t = getInt("Table number: ");
        if (t < 1 || t > 5) throw runtime_error("Table does not exist!");
        string name; cout << "Customer name: "; cin >> ws; getline(cin, name);
        int p = getInt("People: "), from = getInt("Start hour (0-23): "), to = getInt("End hour (1-24): ");
        if (name == "" || p <= 0) throw invalid_argument("Invalid name or people!");
        if (p > seats[t]) throw runtime_error("Not enough seats!");
        if (from < 0 || to > 24 || from >= to) throw invalid_argument("Invalid time!");
        for (Reservation r : res)            // is the table already booked then?
            if (r.table == t && from < r.end && to > r.start) throw runtime_error("Table already reserved at this time!");
        res.push_back({t, name, p, from, to});
        cout << "Reserved!\n";
    }
    void show() {
        if (res.empty()) cout << "No reservations.\n";
        for (Reservation r : res)
            cout << "Table " << r.table << " | " << r.name << " | " << r.people << " people | " << r.start << ":00-" << r.end << ":00\n";
    }
    void order() {
        int t = getInt("Table number: ");
        bool reserved = false;
        for (Reservation r : res) if (r.table == t) reserved = true;
        if (!reserved) throw runtime_error("No reservation for this table!");
        if (ordered[t]) throw runtime_error("Order already exists!");
        int n = getInt("How many items? ");
        if (n <= 0) throw invalid_argument("Items must be more than 0!");
        Bill b;                              // saved only if all items are fine
        while (n--) { string name; cout << "Item name: "; cin >> ws; getline(cin, name); b.addItem(name, getNum("Price: ")); }
        bills[t] = b; ordered[t] = true;
        cout << "Order added!\n";
    }
    void showBill() { getBill(getInt("Table number: ")).show(); }
    void split() {
        Bill b = getBill(getInt("Table number: "));
        cout << "Each pays: Rs. " << (b / getInt("Split between how many? ")).total() << endl;
    }
    void merge() {
        int a = getInt("First table: "), b = getInt("Second table: ");
        if (a == b) throw invalid_argument("Enter two different tables!");
        (getBill(a) + getBill(b)).show();
    }
};

int main() {
    Restaurant r; int c = 0;
    while (c != 7) {
        cout << "\n1.Reserve 2.Order 3.Reservations 4.Bill 5.Split 6.Merge 7.Exit\n";
        c = getInt("Choice: ");
        try {                                // try... and if "throw" happens, catch it
            if (c == 1) r.reserve();
            else if (c == 2) r.order();
            else if (c == 3) r.show();
            else if (c == 4) r.showBill();
            else if (c == 5) r.split();
            else if (c == 6) r.merge();
            else if (c != 7) cout << "Wrong choice!\n";
        } catch (exception& e) { cout << "Error: " << e.what() << endl; }
    }