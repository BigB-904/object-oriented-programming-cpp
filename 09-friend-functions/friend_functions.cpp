// Friend functions and friend classes may read a class's private members.
// Use them sparingly: mainly for operators and for helpers that need the
// internals of two classes at once. Friendship is not inherited or transitive.
#include <iostream>
#include <string>
#include <utility>

class Celsius;  // forward declaration so Fahrenheit can mention it

class Fahrenheit {
    double degrees;

public:
    explicit Fahrenheit(double d) : degrees(d) {}
    friend bool isWarmer(const Fahrenheit& f, const Celsius& c);  // a friend of both classes
};

class Celsius {
    double degrees;

public:
    explicit Celsius(double d) : degrees(d) {}
    friend bool isWarmer(const Fahrenheit& f, const Celsius& c);
};

// Reads the private 'degrees' of both objects
bool isWarmer(const Fahrenheit& f, const Celsius& c) { return (f.degrees - 32) * 5 / 9 > c.degrees; }

// Friend class: every member function of Auditor can see Vault's private data
class Vault {
    std::string accessCode;
    double goldKg;
    friend class Auditor;

public:
    Vault(std::string code, double gold) : accessCode(std::move(code)), goldKg(gold) {}
};

class Auditor {
public:
    void inspect(const Vault& v) const {
        std::cout << "  Auditor report: code " << v.accessCode << ", " << v.goldKg << " kg of gold\n";
    }
};

// Friend operators: the left operand doesn't have to be the class itself
class Vector2D {
    double x, y;

public:
    Vector2D(double x, double y) : x(x), y(y) {}

    friend Vector2D operator*(double k, const Vector2D& v) { return {k * v.x, k * v.y}; }  // 3 * v
    friend Vector2D operator+(const Vector2D& a, const Vector2D& b) { return {a.x + b.x, a.y + b.y}; }
    friend std::ostream& operator<<(std::ostream& out, const Vector2D& v) {
        return out << '(' << v.x << ", " << v.y << ')';
    }
};

int main() {
    std::cout << "Friend function shared by two classes:\n";
    Fahrenheit summer(98.6);
    Celsius room(25);
    std::cout << "  Is 98.6 F warmer than 25 C? " << (isWarmer(summer, room) ? "yes" : "no") << '\n';
    std::cout << "  Is 50 F warmer than 25 C?   " << (isWarmer(Fahrenheit(50), room) ? "yes" : "no") << "\n\n";

    std::cout << "Friend class:\n";
    Vault vault("7Q-4419", 12.5);
    Auditor().inspect(vault);
    // std::cout << vault.goldKg;  // compile error: main is not a friend

    std::cout << "\nFriend operators:\n";
    Vector2D v(1.5, -2), w(4, 1);
    std::cout << "  v = " << v << ", w = " << w << '\n';
    std::cout << "  3 * v = " << 3 * v << '\n';
    std::cout << "  v + w = " << v + w << '\n';
    return 0;
}
