// Classes and objects: a class is a blueprint, an object is one instance of it.
// Data members hold an object's state; member functions define its behaviour.
#include <iomanip>
#include <iostream>
#include <string>

class BankAccount {
private:  // only the class's own functions can touch these
    std::string owner;
    std::string accountNumber;
    double balance;

public:   // the interface everyone else uses
    BankAccount(const std::string& owner, const std::string& accountNumber, double openingBalance)
        : owner(owner), accountNumber(accountNumber), balance(openingBalance) {}

    void deposit(double amount) {
        if (amount <= 0) {
            std::cout << "  Rejected: deposit must be positive\n";
            return;
        }
        balance += amount;
        std::cout << "  Deposited " << amount << " into " << accountNumber << '\n';
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            std::cout << "  Rejected: " << accountNumber << " has only " << balance << '\n';
            return false;
        }
        balance -= amount;
        std::cout << "  Withdrew " << amount << " from " << accountNumber << '\n';
        return true;
    }

    // Objects of the same class can call each other's public functions
    bool transferTo(BankAccount& other, double amount) {
        std::cout << "  Transfer " << amount << ": " << accountNumber << " -> " << other.accountNumber << '\n';
        if (!withdraw(amount)) return false;
        other.deposit(amount);
        return true;
    }

    double getBalance() const { return balance; }  // const: promises not to modify the object

    void print() const {
        std::cout << "  " << std::left << std::setw(14) << owner << std::setw(10) << accountNumber << std::right
                  << std::setw(10) << balance << '\n';
    }
};

int main() {
    std::cout << std::fixed << std::setprecision(2);

    // Two objects built from the same blueprint, each with its own data
    BankAccount ali("Ali Hassan", "AC-1001", 5000);
    BankAccount zara("Zara Sheikh", "AC-1002", 1200);

    std::cout << "Opening balances:\n";
    ali.print();
    zara.print();

    std::cout << "\nTransactions:\n";
    ali.deposit(2500);
    zara.withdraw(2000);
    ali.transferTo(zara, 3000);
    ali.deposit(-50);

    // A pointer to an object uses -> instead of .
    BankAccount* selected = &zara;
    std::cout << "\nZara's balance through a pointer: " << selected->getBalance() << '\n';

    std::cout << "\nClosing balances:\n";
    ali.print();
    zara.print();
    return 0;
}
