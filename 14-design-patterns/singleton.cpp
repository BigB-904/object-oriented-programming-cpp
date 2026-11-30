// Singleton (creational): a class with exactly one instance and a global
// access point. This is the "Meyers singleton": a function-local static,
// which C++11 guarantees is created once, on first use, and thread-safely.
#include <iostream>
#include <string>
#include <vector>

class Logger {
    std::vector<std::string> entries;

    Logger() { std::cout << "  (Logger created on first use)\n"; }  // private: nobody else can construct it

public:
    Logger(const Logger&) = delete;  // no copies...
    Logger& operator=(const Logger&) = delete;

    static Logger& instance() {
        static Logger theOne;
        return theOne;
    }

    void log(const std::string& message) {
        entries.push_back(message);
        std::cout << "  [log #" << entries.size() << "] " << message << '\n';
    }

    std::size_t count() const { return entries.size(); }
};

// Two unrelated parts of a program share the same logger
void loginService() { Logger::instance().log("user signed in"); }
void paymentService() { Logger::instance().log("payment processed"); }

int main() {
    std::cout << "Program starts (no logger yet)\n";
    loginService();
    paymentService();

    Logger& a = Logger::instance();
    Logger& b = Logger::instance();
    std::cout << "  Same object? " << (&a == &b ? "yes" : "no") << ", total entries: " << a.count() << '\n';

    std::cout << "\nUse with care: a singleton is global state, which makes code harder to test.\n";
    return 0;
}
