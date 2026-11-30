// Shallow vs deep copy, and the Rule of Five.
// If a class owns a resource (here: heap memory), it must define how it is
// copied, moved and released. Otherwise two objects end up sharing one buffer
// and both try to delete it.
#include <iostream>
#include <utility>

class IntArray {
    int* data;
    std::size_t size;

public:
    explicit IntArray(std::size_t n) : data(new int[n]{}), size(n) { std::cout << "  allocate " << n << " ints\n"; }

    // 1. Destructor: free what we own
    ~IntArray() { delete[] data; }

    // 2. Copy constructor: deep copy, so each object owns separate memory
    IntArray(const IntArray& other) : data(new int[other.size]), size(other.size) {
        for (std::size_t i = 0; i < size; ++i) data[i] = other.data[i];
        std::cout << "  deep copy (copy constructor)\n";
    }

    // 3. Copy assignment: allocate first, then free the old buffer
    IntArray& operator=(const IntArray& other) {
        if (this == &other) return *this;  // self-assignment guard
        int* fresh = new int[other.size];
        for (std::size_t i = 0; i < other.size; ++i) fresh[i] = other.data[i];
        delete[] data;
        data = fresh;
        size = other.size;
        std::cout << "  deep copy (copy assignment)\n";
        return *this;
    }

    // 4. Move constructor: steal the buffer instead of copying every element
    IntArray(IntArray&& other) noexcept : data(other.data), size(other.size) {
        other.data = nullptr;
        other.size = 0;
        std::cout << "  move constructor (no allocation)\n";
    }

    // 5. Move assignment
    IntArray& operator=(IntArray&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            size = other.size;
            other.data = nullptr;
            other.size = 0;
        }
        std::cout << "  move assignment (no allocation)\n";
        return *this;
    }

    int& operator[](std::size_t i) { return data[i]; }
    std::size_t length() const { return size; }

    void print(const char* name) const {
        std::cout << "  " << name << " = [ ";
        for (std::size_t i = 0; i < size; ++i) std::cout << data[i] << ' ';
        std::cout << "]\n";
    }
};

IntArray makeSquares(std::size_t n) {
    IntArray result(n);
    for (std::size_t i = 0; i < n; ++i) result[i] = static_cast<int>(i * i);
    return result;  // moved (or elided) out, never deep-copied
}

int main() {
    std::cout << "Create a:\n";
    IntArray a(4);
    for (std::size_t i = 0; i < a.length(); ++i) a[i] = static_cast<int>(i + 1) * 10;
    a.print("a");

    std::cout << "\nCopy a into b, then change b:\n";
    IntArray b = a;
    b[0] = 999;
    a.print("a");
    b.print("b");
    std::cout << "  a is unchanged because b has its own memory.\n";

    std::cout << "\nAssign a to an existing array c:\n";
    IntArray c(2);
    c = a;
    c.print("c");

    std::cout << "\nMove a into d:\n";
    IntArray d = std::move(a);
    d.print("d");
    a.print("a");
    std::cout << "  a is now empty but still safe to destroy.\n";

    std::cout << "\nReturn from a function:\n";
    IntArray squares = makeSquares(5);
    squares.print("squares");

    std::cout << "\nTip: prefer std::vector or smart pointers so the compiler-generated\n"
                 "versions are already correct (the Rule of Zero).\n";
    return 0;
}
