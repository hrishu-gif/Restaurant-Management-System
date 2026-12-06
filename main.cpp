#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

// Convert HH:MM time into minutes
int convertTime(string time) {
    int hour, minute;
    char colon;

    stringstream ss(time);

    if (!(ss >> hour >> colon >> minute) ||
        colon != ':' || hour < 0 || hour > 23 ||
        minute < 0 || minute > 59) {
        throw invalid_argument("Invalid time format!");
    }

    return hour * 60 + minute;
}

// TABLE CLASS 
class Table {
public:
    int tableNumber;
    int capacity;

    Table(int number, int seats) {
        tableNumber = number;
        capacity = seats;
    }
};

//  RESERVATION CLASS 

class Reservation {
public:
    int tableNumber;
    string customerName;
    int partySize;
    int startTime;
    int endTime;

    Reservation(int table, string name, int people,
                int start, int end) {

        if (people <= 0)
            throw invalid_argument("Party size must be positive!");

        if (start >= end)
            throw invalid_argument("Invalid reservation time!");

        tableNumber = table;
        customerName = name;
        partySize = people;
        startTime = start;
        endTime = end;
    }

    void display() const {
        cout << left << setw(12) << tableNumber
             << setw(20) << customerName
             << setw(12) << partySize << endl;
    }
};

//  BILL CLASS

class Bill {
private:
    double subtotal;
    double serviceCharge;
    vector<string> items;

public:

    // Default constructor
    Bill() {
        subtotal = 0;
        serviceCharge = 10.0;
    }

    // Parameterized constructor
    Bill(double amount, double charge = 10.0) {
        if (amount < 0 || charge < 0)
            throw invalid_argument("Invalid bill amount!");

        subtotal = amount;
        serviceCharge = charge;
    }

    // Add item using this pointer
    Bill* addItem(string item, double price) {
        if (price < 0)
            throw invalid_argument("Invalid item price!");

        items.push_back(item);
        subtotal += price;

        return this;
    }

    double getTotal() const {
        return subtotal + (subtotal * serviceCharge / 100);
    }

    void display() const {
        cout << "\n---------- BILL ----------\n";

        for (const string& item : items) {
            cout << item << endl;
        }

        cout << fixed << setprecision(2);
        cout << "Subtotal: Rs. " << subtotal << endl;
        cout << "Service Charge: "
             << serviceCharge << "%\n";

        cout << "Total: Rs. " << getTotal() << endl;
    }

    // Overload + operator to merge bills
    Bill operator+(const Bill& other) const {
        Bill result(subtotal + other.subtotal,
                    serviceCharge);

        result.items = items;

        for (const string& item : other.items) {
            result.items.push_back(item);
        }

        return result;
    }

    // Overload / operator to split bills
    Bill operator/(int diners) const {
        if (diners <= 0)
            throw invalid_argument("Invalid party size!");

        Bill result(subtotal / diners, serviceCharge);
        return result;
    }
};

//  ORDER CLASS 

class Order {
public:
    int tableNumber;
    Bill bill;

    Order(int table) {
        tableNumber = table;
    }
};

//  RESTAURANT MANAGER

class RestaurantManager {
private:
    vector<Table> tables;
    vector<Reservation> reservations;
    vector<Order> orders;

public:

    RestaurantManager() {
        tables.push_back(Table(1, 2));
        tables.push_back(Table(2, 4));
        tables.push_back(Table(3, 4));
        tables.push_back(Table(4, 6));
        tables.push_back(Table(5, 6));
    }

    // Reserve a table
    void reserveTable(int tableNo, string name,
                      int people, string start,
                      string end) {

        int startMinutes = convertTime(start);
        int endMinutes = convertTime(end);

        bool found = false;

        for (const Table& table : tables) {
            if (table.tableNumber == tableNo) {
                found = true;

                if (people > table.capacity)
                    throw runtime_error("Table capacity exceeded!");

                break;
            }
        }

        if (!found)
            throw runtime_error("Table does not exist!");

        // Check overlapping reservations
        for (const Reservation& r : reservations) {

            if (r.tableNumber == tableNo &&
                startMinutes < r.endTime &&
                endMinutes > r.startTime) {

                throw runtime_error(
                    "Table already reserved for this time!"
                );
            }
        }

        reservations.push_back(
            Reservation(tableNo, name, people,
                        startMinutes, endMinutes)
        );

        cout << "\nReservation successful!\n";
    }

    // Display reservations
    void displayReservations() const {
        cout << "\n------- RESERVATIONS -------\n";

        cout << left << setw(12) << "Table"
             << setw(20) << "Customer"
             << setw(12) << "People" << endl;

        for (const Reservation& r : reservations) {
            r.display();
        }

        if (reservations.empty())
            cout << "No reservations found.\n";
    }

    // Add food items to an order
    void addOrder(int tableNo) {

        bool reserved = false;

        for (const Reservation& r : reservations) {
            if (r.tableNumber == tableNo) {
                reserved = true;
                break;
            }
        }

        if (!reserved)
            throw runtime_error("No reservation found for this table!");

        for (Order& order : orders) {
            if (order.tableNumber == tableNo) {
                throw runtime_error("Order already exists for this table!");
            }
        }

        orders.push_back(Order(tableNo));

        Bill* current = &orders.back().bill;

        int count;
        cout << "Enter number of food items: ";
        cin >> count;

        if (count <= 0) {
            orders.pop_back();
            throw invalid_argument("Invalid number of items!");
        }

        for (int i = 0; i < count; i++) {
            string item;
            double price;

            cout << "Enter item name: ";
            cin >> ws;
            getline(cin, item);

            cout << "Enter price: ";
            cin >> price;

            current = current->addItem(item, price);
        }

        cout << "\nOrder added successfully!\n";
    }

    // Display bill
    void displayBill(int tableNo) const {
        for (const Order& order : orders) {
            if (order.tableNumber == tableNo) {
                order.bill.display();
                return;
            }
        }

        throw runtime_error("No bill found for this table!");
    }

    // Split bill
    void splitBill(int tableNo, int diners) const {
        for (const Order& order : orders) {
            if (order.tableNumber == tableNo) {
                Bill individual = order.bill / diners;

                cout << "\nEach person has to pay: Rs. "
                     << fixed << setprecision(2)
                     << individual.getTotal() << endl;

                return;
            }
        }

        throw runtime_error("No bill found!");
    }

    // Merge two bills
    void mergeBills(int table1, int table2) const {
        const Bill* first = nullptr;
        const Bill* second = nullptr;

        for (const Order& order : orders) {
            if (order.tableNumber == table1)
                first = &order.bill;

            if (order.tableNumber == table2)
                second = &order.bill;
        }

        if (first == nullptr || second == nullptr)
            throw runtime_error("One or both bills not found!");

        Bill combined = *first + *second;

        cout << "\n------- COMBINED BILL -------\n";
        combined.display();
    }
};

//  MAIN FUNCTION 

int main() {

    RestaurantManager restaurant;
    int choice;

    cout << fixed << setprecision(2);

    while (true) {

        cout << "\n================================\n";
        cout << "   RESTAURANT MANAGEMENT SYSTEM\n";
        cout << "================================\n";

        cout << "1. Reserve a Table\n";
        cout << "2. Add Food Order\n";
        cout << "3. Display Reservations\n";
        cout << "4. Generate Bill\n";
        cout << "5. Split Bill\n";
        cout << "6. Merge Bills\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid number!\n";
            continue;
        }

        try {

            if (choice == 1) {

                int table, people;
                string name, start, end;

                cout << "Enter table number: ";
                cin >> table;

                cout << "Enter customer name: ";
                cin >> ws;
                getline(cin, name);

                cout << "Enter number of people: ";
                cin >> people;

                cout << "Enter start time (HH:MM): ";
                cin >> start;

                cout << "Enter end time (HH:MM): ";
                cin >> end;

                restaurant.reserveTable(
                    table, name, people, start, end
                );
            }

            else if (choice == 2) {
                int table;

                cout << "Enter table number: ";
                cin >> table;

                restaurant.addOrder(table);
            }

            else if (choice == 3) {
                restaurant.displayReservations();
            }

            else if (choice == 4) {
                int table;

                cout << "Enter table number: ";
                cin >> table;

                restaurant.displayBill(table);
            }

            else if (choice == 5) {
                int table, diners;

                cout << "Enter table number: ";
                cin >> table;

                cout << "Enter number of diners: ";
                cin >> diners;

                restaurant.splitBill(table, diners);
            }

            else if (choice == 6) {
                int table1, table2;

                cout << "Enter first table number: ";
                cin >> table1;

                cout << "Enter second table number: ";
                cin >> table2;

                restaurant.mergeBills(table1, table2);
            }

            else if (choice == 7) {
                cout << "Thank you for visiting!\n";
                break;
            }

            else {
                cout << "Invalid choice!\n";
            }

        }
        catch (const exception& e) {
            cout << "\nError: " << e.what() << endl;
        }
    }

    return 0;
}
