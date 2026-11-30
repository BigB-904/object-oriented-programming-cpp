// Constructors and destructors: default, parameterised, delegating and copy
// constructors, member initialiser lists, and when objects are destroyed.
#include <iostream>
#include <string>

class Point {
    double x, y;
    std::string label;

public:
    // Delegating constructor: reuses the parameterised constructor
    Point() : Point(0, 0, "origin") { std::cout << "  [default ctor]\n"; }

    // Member initialiser list: members are initialised, not assigned
    Point(double x, double y, const std::string& label = "point") : x(x), y(y), label(label) {
        std::cout << "  [param ctor]   " << label << '\n';
    }

    // Copy constructor: called when a new object is made from an existing one
    Point(const Point& other) : x(other.x), y(other.y), label(other.label + "-copy") {
        std::cout << "  [copy ctor]    " << label << '\n';
    }

    // Destructor: runs automatically when the object's lifetime ends
    ~Point() { std::cout << "  [destructor]   " << label << '\n'; }

    void print() const { std::cout << "  " << label << " = (" << x << ", " << y << ")\n"; }
};

void byValue(Point p) {  // passing by value makes a copy...
    p.print();
}                        // ...which is destroyed when the function returns

void byReference(const Point& p) {  // no copy at all
    p.print();
}

int main() {
    std::cout << "Creating objects:\n";
    Point a;
    Point b(3, 4, "B");
    Point c = b;  // copy constructor, not assignment

    std::cout << "\nPass by value:\n";
    byValue(b);

    std::cout << "\nPass by const reference:\n";
    byReference(b);

    std::cout << "\nInner scope:\n";
    {
        Point temp(9, 9, "temp");
    }  // temp is destroyed right here

    std::cout << "\nObject on the heap:\n";
    Point* heap = new Point(1, 2, "heap");
    heap->print();
    delete heap;  // destructor runs on delete, never automatically for raw pointers

    std::cout << "\nEnd of main: remaining objects are destroyed in reverse order of creation\n";
    return 0;
}
