// Relationships between objects:
//  - Composition (strong HAS-A): the part is created and destroyed with the whole.
//  - Aggregation (weak HAS-A): the whole refers to parts that live on their own.
//  - Association (USES-A): independent objects that work with each other briefly.
// Prefer composition over inheritance when the relationship is HAS-A, not IS-A.
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// ---------- Composition ----------
class Engine {
    int horsepower;

public:
    explicit Engine(int hp) : horsepower(hp) { std::cout << "  Engine built (" << hp << " hp)\n"; }
    ~Engine() { std::cout << "  Engine scrapped\n"; }
    void start() const { std::cout << "  Engine starts: " << horsepower << " hp\n"; }
};

class Car {
    std::string model;
    Engine engine;  // owned by value: lives and dies with the Car

public:
    Car(std::string model, int hp) : model(std::move(model)), engine(hp) {
        std::cout << "  Car assembled: " << this->model << '\n';
    }
    ~Car() { std::cout << "  Car destroyed: " << model << '\n'; }
    void drive() const {
        engine.start();
        std::cout << "  Driving the " << model << '\n';
    }
};

// ---------- Aggregation ----------
class Professor {
    std::string name;

public:
    explicit Professor(std::string name) : name(std::move(name)) {}
    ~Professor() { std::cout << "  Professor " << name << " leaves\n"; }
    const std::string& getName() const { return name; }
};

class Department {
    std::string title;
    std::vector<const Professor*> faculty;  // refers to professors, does not own them

public:
    explicit Department(std::string title) : title(std::move(title)) {}
    ~Department() { std::cout << "  Department of " << title << " closed (professors are not destroyed)\n"; }
    void hire(const Professor& p) { faculty.push_back(&p); }
    void list() const {
        std::cout << "  " << title << " faculty:";
        for (const Professor* p : faculty) std::cout << ' ' << p->getName() << ';';
        std::cout << '\n';
    }
};

// ---------- Association ----------
class Patient {
    std::string name;

public:
    explicit Patient(std::string name) : name(std::move(name)) {}
    const std::string& getName() const { return name; }
};

class Doctor {
    std::string name;

public:
    explicit Doctor(std::string name) : name(std::move(name)) {}
    void examine(const Patient& p) const { std::cout << "  " << name << " examines " << p.getName() << '\n'; }
};

int main() {
    std::cout << "Composition: the engine is created and destroyed with the car\n";
    {
        Car car("Civic", 158);
        car.drive();
    }

    std::cout << "\nAggregation: professors outlive their department\n";
    Professor p1("Dr. Saima"), p2("Dr. Imran");
    {
        Department cs("Computer Science");
        cs.hire(p1);
        cs.hire(p2);
        cs.list();
    }
    std::cout << "  " << p1.getName() << " and " << p2.getName() << " still exist\n";

    std::cout << "\nAssociation: objects meet, then go their own way\n";
    Doctor doctor("Dr. Farah");
    Patient patient("Usman");
    doctor.examine(patient);

    std::cout << "\nEnd of main:\n";
    return 0;
}
