// Templates: write code once, use it with many types (generic programming).
// Function templates, class templates, multiple and non-type template
// parameters, and full template specialisation.
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Function template: the compiler generates one version per type used
template <typename T>
T maxOf(const T& a, const T& b) {
    return (a > b) ? a : b;
}

template <typename T>
void printAll(const std::string& label, const std::vector<T>& items) {
    std::cout << "  " << label << ": ";
    for (const T& item : items) std::cout << item << ' ';
    std::cout << '\n';
}

// Class template: a stack for any element type
template <typename T>
class Stack {
    std::vector<T> items;

public:
    void push(const T& item) { items.push_back(item); }

    T pop() {
        if (items.empty()) throw std::out_of_range("pop from an empty stack");
        T top = items.back();
        items.pop_back();
        return top;
    }

    const T& peek() const {
        if (items.empty()) throw std::out_of_range("peek at an empty stack");
        return items.back();
    }

    bool empty() const { return items.empty(); }
    std::size_t size() const { return items.size(); }
};

// Two type parameters
template <typename K, typename V>
struct Pair {
    K key;
    V value;
    void print() const { std::cout << "  " << key << " -> " << value << '\n'; }
};

// Non-type parameter: the size is part of the type, fixed at compile time
template <typename T, std::size_t N>
class FixedArray {
    T data[N]{};

public:
    T& operator[](std::size_t i) {
        if (i >= N) throw std::out_of_range("index out of range");
        return data[i];
    }
    constexpr std::size_t size() const { return N; }
    T sum() const {
        T total{};
        for (const T& x : data) total += x;
        return total;
    }
};

// Full specialisation: a custom version for specific types
template <typename T>
std::string describe(const T&) {
    return "some value";
}

template <>
std::string describe<int>(const int& x) {
    return "the integer " + std::to_string(x);
}

template <>
std::string describe<std::string>(const std::string& s) {
    return "the text \"" + s + "\"";
}

// Uses Stack<char> to check that brackets are balanced
bool isBalanced(const std::string& expr) {
    Stack<char> open;
    for (char c : expr) {
        if (c == '(' || c == '[' || c == '{') {
            open.push(c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (open.empty()) return false;
            char top = open.pop();
            if ((c == ')' && top != '(') || (c == ']' && top != '[') || (c == '}' && top != '{')) return false;
        }
    }
    return open.empty();
}

int main() {
    std::cout << "Function templates:\n";
    std::cout << "  maxOf(3, 7)            = " << maxOf(3, 7) << '\n';
    std::cout << "  maxOf(2.5, 1.5)        = " << maxOf(2.5, 1.5) << '\n';
    std::cout << "  maxOf(\"apple\", \"pear\") = " << maxOf(std::string("apple"), std::string("pear")) << '\n';
    printAll("ints", std::vector<int>{4, 8, 15, 16, 23, 42});
    printAll("words", std::vector<std::string>{"generic", "code", "rocks"});

    std::cout << "\nClass template Stack<T>:\n";
    Stack<int> numbers;
    for (int i = 1; i <= 5; ++i) numbers.push(i * i);
    std::cout << "  popping " << numbers.size() << " ints: ";
    while (!numbers.empty()) std::cout << numbers.pop() << ' ';
    std::cout << '\n';

    for (std::string expr : {"{[()()]}", "([)]", "((a+b)*c"}) {
        std::cout << "  " << expr << " is " << (isBalanced(expr) ? "balanced" : "NOT balanced") << '\n';
    }

    std::cout << "\nTwo type parameters:\n";
    Pair<std::string, int> score{"Ayesha", 92};
    Pair<int, double> reading{7, 36.6};
    score.print();
    reading.print();

    std::cout << "\nNon-type parameter FixedArray<double, 4>:\n";
    FixedArray<double, 4> temps;
    temps[0] = 21.5;
    temps[1] = 23.0;
    temps[2] = 19.5;
    temps[3] = 24.0;
    std::cout << "  size " << temps.size() << ", sum " << temps.sum() << '\n';
    try {
        temps[10] = 1;
    } catch (const std::out_of_range& e) {
        std::cout << "  Error: " << e.what() << '\n';
    }

    std::cout << "\nSpecialisation:\n";
    std::cout << "  " << describe(42) << '\n';
    std::cout << "  " << describe(std::string("hello")) << '\n';
    std::cout << "  " << describe(3.14) << "   (no specialisation for double)\n";
    return 0;
}
