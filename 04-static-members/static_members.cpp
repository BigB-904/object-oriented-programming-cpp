// Static members belong to the class itself, not to any single object.
// All objects share one copy, and static functions can be called without an object.
#include <iomanip>
#include <iostream>
#include <string>

class Order {
    static int nextId;      // shared ID generator
    static int liveOrders;  // how many Order objects exist right now
    static double taxRate;  // one rate for every order

    int id;
    std::string item;
    double price;

public:
    Order(const std::string& item, double price) : id(nextId++), item(item), price(price) { ++liveOrders; }
    Order(const Order&) = delete;  // keep the counter honest: no copies
    Order& operator=(const Order&) = delete;
    ~Order() { --liveOrders; }

    double total() const { return price * (1 + taxRate); }
    void print() const {
        std::cout << "  Order #" << id << ": " << std::left << std::setw(10) << item << std::right << std::setw(10)
                  << total() << '\n';
    }

    // Static member functions have no 'this', so they can only use static data
    static int count() { return liveOrders; }
    static void setTaxRate(double rate) { taxRate = rate; }
};

// Static data members are defined once, outside the class
// (since C++17 you can also write: inline static int nextId = 1; inside the class)
int Order::nextId = 1;
int Order::liveOrders = 0;
double Order::taxRate = 0.17;

int main() {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Orders before any are created: " << Order::count() << "\n\n";

    Order a("Keyboard", 4500);
    Order b("Monitor", 38000);
    {
        Order c("Mouse", 1800);
        std::cout << "Inside the block, live orders: " << Order::count() << '\n';
        c.print();
    }
    std::cout << "After the block, live orders: " << Order::count() << "\n\n";

    std::cout << "With 17% tax:\n";
    a.print();
    b.print();

    Order::setTaxRate(0.05);  // changes it for every order at once
    std::cout << "\nAfter the tax rate drops to 5%:\n";
    a.print();
    b.print();

    Order d("Webcam", 6500);
    std::cout << "\nNew order keeps counting IDs (3 was used by the destroyed order):\n";
    d.print();
    return 0;
}
