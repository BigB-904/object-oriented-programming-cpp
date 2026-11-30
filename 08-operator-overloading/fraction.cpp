// Operator overloading: let your own types use natural syntax.
// A Fraction class with + - * / , comparisons, unary minus, +=, prefix and
// postfix ++, stream input/output, and an explicit conversion to double.
#include <iostream>
#include <numeric>  // std::gcd
#include <sstream>
#include <stdexcept>

class Fraction {
    long long num, den;

    // Keep every fraction in lowest terms with a positive denominator
    void normalize() {
        if (den == 0) throw std::invalid_argument("denominator cannot be zero");
        if (den < 0) {
            num = -num;
            den = -den;
        }
        long long g = std::gcd(num, den);
        if (g > 1) {
            num /= g;
            den /= g;
        }
    }

public:
    // Not explicit on purpose: lets an int like 2 convert to the fraction 2/1
    Fraction(long long numerator = 0, long long denominator = 1) : num(numerator), den(denominator) { normalize(); }

    // Binary arithmetic operators
    Fraction operator+(const Fraction& o) const { return {num * o.den + o.num * den, den * o.den}; }
    Fraction operator-(const Fraction& o) const { return {num * o.den - o.num * den, den * o.den}; }
    Fraction operator*(const Fraction& o) const { return {num * o.num, den * o.den}; }
    Fraction operator/(const Fraction& o) const {
        if (o.num == 0) throw std::domain_error("division by zero");
        return {num * o.den, den * o.num};
    }

    Fraction operator-() const { return {-num, den}; }  // unary minus

    Fraction& operator+=(const Fraction& o) { return *this = *this + o; }

    Fraction& operator++() {  // prefix: ++f
        num += den;
        return *this;
    }
    Fraction operator++(int) {  // postfix: f++ (the int is just a marker)
        Fraction old = *this;
        ++*this;
        return old;
    }

    bool operator==(const Fraction& o) const { return num == o.num && den == o.den; }
    bool operator!=(const Fraction& o) const { return !(*this == o); }
    bool operator<(const Fraction& o) const { return num * o.den < o.num * den; }
    bool operator>(const Fraction& o) const { return o < *this; }

    explicit operator double() const { return static_cast<double>(num) / den; }

    // Stream operators must be non-members; friend gives them access to num/den
    friend std::ostream& operator<<(std::ostream& out, const Fraction& f) {
        out << f.num;
        if (f.den != 1) out << '/' << f.den;
        return out;
    }

    friend std::istream& operator>>(std::istream& in, Fraction& f) {
        long long n, d;
        char slash;
        if (in >> n >> slash >> d && slash == '/' && d != 0) f = Fraction(n, d);
        else in.setstate(std::ios::failbit);
        return in;
    }
};

int main() {
    Fraction a(1, 2), b(3, 4), c(6, -8);
    std::cout << "a = " << a << ", b = " << b << ", c = " << c << "   (6/-8 is stored as -3/4)\n\n";

    std::cout << "a + b = " << a + b << '\n';
    std::cout << "a - b = " << a - b << '\n';
    std::cout << "a * b = " << a * b << '\n';
    std::cout << "a / b = " << a / b << '\n';
    std::cout << "-a    = " << -a << '\n';
    std::cout << "a + 2 = " << a + 2 << "   (2 becomes 2/1 through the constructor)\n\n";

    std::cout << std::boolalpha;
    std::cout << "a < b      : " << (a < b) << '\n';
    std::cout << "a == 2/4   : " << (a == Fraction(2, 4)) << '\n';
    std::cout << "b + c == 0 : " << (b + c == 0) << "\n\n";

    Fraction sum;
    for (int i = 1; i <= 4; ++i) sum += Fraction(1, i * (i + 1));
    std::cout << "1/2 + 1/6 + 1/12 + 1/20 = " << sum << '\n';

    Fraction f(1, 3);
    Fraction before = f++;
    std::cout << "f++ returned " << before << ", f is now " << f << '\n';
    std::cout << "++f returned " << ++f << '\n';

    std::cout << "7/8 as a double: " << static_cast<double>(Fraction(7, 8)) << '\n';

    std::istringstream input("5/6");
    Fraction parsed;
    input >> parsed;
    std::cout << "Read \"5/6\" from a stream: " << parsed << "\n\n";

    try {
        std::cout << a / Fraction(0) << '\n';
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << '\n';
    }
    return 0;
}
