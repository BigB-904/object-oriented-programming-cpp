// Exception handling: separate error handling from the normal flow of logic.
// throw / try / catch, standard exceptions, a custom exception hierarchy,
// rethrowing, catch-all, and how destructors still run during stack unwinding.
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// A custom hierarchy: catch BankError to handle any banking problem
class BankError : public std::runtime_error {
public:
    explicit BankError(const std::string& message) : std::runtime_error(message) {}
};

class InsufficientFunds : public BankError {
    double shortBy;

public:
    InsufficientFunds(double requested, double available)
        : BankError("insufficient funds"), shortBy(requested - available) {}
    double shortfall() const { return shortBy; }
};

class InvalidAmount : public BankError {
    static std::string describe(double amount) {
        std::ostringstream out;
        out << "invalid amount " << amount;
        return out.str();
    }

public:
    explicit InvalidAmount(double amount) : BankError(describe(amount)) {}
};

class Account {
    double balance;

public:
    explicit Account(double opening) : balance(opening) {}

    void withdraw(double amount) {
        if (amount <= 0) throw InvalidAmount(amount);
        if (amount > balance) throw InsufficientFunds(amount, balance);
        balance -= amount;
    }

    double getBalance() const noexcept { return balance; }  // noexcept: promises never to throw
};

// RAII: the destructor does the cleanup, so it happens even when an exception escapes
class ScopeGuard {
    std::string resource;

public:
    explicit ScopeGuard(std::string r) : resource(std::move(r)) { std::cout << "    acquire " << resource << '\n'; }
    ~ScopeGuard() { std::cout << "    release " << resource << '\n'; }
};

double safeDivide(double a, double b) {
    if (b == 0) throw std::domain_error("division by zero");
    return a / b;
}

void processPayment(Account& account, double amount) {
    ScopeGuard lock("account lock");
    account.withdraw(amount);  // if this throws, 'lock' is still released
    std::cout << "    paid " << amount << ", balance " << account.getBalance() << '\n';
}

void processAndLog(Account& account, double amount) {
    try {
        processPayment(account, amount);
    } catch (const BankError& e) {
        std::cout << "    [log] " << e.what() << ", passing it up\n";
        throw;  // rethrow the same exception to the caller
    }
}

int main() {
    std::cout << "1. Standard library exceptions\n";
    std::vector<int> v = {1, 2, 3};
    try {
        int x = v.at(10);  // at() checks bounds, [] does not
        std::cout << x;
    } catch (const std::out_of_range&) {
        std::cout << "  out_of_range: index 10 in a vector of size 3\n";
    }
    try {
        int n = std::stoi("abc");
        std::cout << n;
    } catch (const std::invalid_argument&) {
        std::cout << "  invalid_argument: \"abc\" is not a number\n";
    }
    try {
        double ok = safeDivide(10, 4);
        std::cout << "  10 / 4 = " << ok << '\n';
        double bad = safeDivide(10, 0);
        std::cout << bad;
    } catch (const std::domain_error& e) {
        std::cout << "  domain_error: " << e.what() << '\n';
    }

    std::cout << "\n2. Custom exceptions (most specific catch first)\n";
    Account account(1000);
    for (double amount : {300.0, -50.0, 5000.0}) {
        try {
            account.withdraw(amount);
            std::cout << "  withdrew " << amount << ", balance " << account.getBalance() << '\n';
        } catch (const InsufficientFunds& e) {
            std::cout << "  " << e.what() << ": short by " << e.shortfall() << '\n';
        } catch (const BankError& e) {
            std::cout << "  bank error: " << e.what() << '\n';
        }
    }

    std::cout << "\n3. Stack unwinding, RAII and rethrow\n";
    try {
        processAndLog(account, 200);
        processAndLog(account, 9999);
        std::cout << "  (never printed)\n";
    } catch (const std::exception& e) {
        std::cout << "  main caught: " << e.what() << '\n';
    }

    std::cout << "\n4. catch (...) catches anything\n";
    try {
        throw 42;  // you can throw any type, but prefer classes derived from std::exception
    } catch (...) {
        std::cout << "  caught an exception of unknown type\n";
    }
    return 0;
}
