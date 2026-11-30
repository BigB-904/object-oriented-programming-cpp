// Smart pointers free heap memory automatically (RAII), so no manual delete:
//  - unique_ptr: exactly one owner; cannot be copied, only moved
//  - shared_ptr: shared ownership; freed when the last owner goes away
//  - weak_ptr:   watches a shared_ptr without owning it; breaks reference cycles
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Resource {
    std::string name;

public:
    explicit Resource(std::string n) : name(std::move(n)) { std::cout << "  + acquired " << name << '\n'; }
    ~Resource() { std::cout << "  - released " << name << '\n'; }
    void use() const { std::cout << "  using " << name << '\n'; }
};

std::unique_ptr<Resource> openConnection(const std::string& host) {  // a factory hands over ownership
    return std::make_unique<Resource>("connection to " + host);
}

void consume(std::unique_ptr<Resource> r) {  // takes ownership
    r->use();
}  // r is destroyed here

struct Child;

struct Parent {
    std::string name;
    std::vector<std::shared_ptr<Child>> children;
    explicit Parent(std::string n) : name(std::move(n)) {}
    ~Parent() { std::cout << "  - parent " << name << " destroyed\n"; }
};

struct Child {
    std::string name;
    std::weak_ptr<Parent> parent;  // a shared_ptr here would form a cycle and leak both objects
    explicit Child(std::string n) : name(std::move(n)) {}
    ~Child() { std::cout << "  - child " << name << " destroyed\n"; }

    void whoIsMyParent() const {
        if (auto p = parent.lock()) std::cout << "  " << name << "'s parent is " << p->name << '\n';
        else std::cout << "  " << name << "'s parent no longer exists\n";
    }
};

int main() {
    std::cout << "1. unique_ptr\n";
    {
        auto file = std::make_unique<Resource>("file handle");
        file->use();
        // auto copy = file;           // compile error: unique_ptr cannot be copied
        auto owner = std::move(file);  // ownership moves; 'file' is now empty
        std::cout << "  file is " << (file ? "valid" : "empty") << " after the move\n";
        consume(std::move(owner));
        std::cout << "  back in main\n";

        auto conn = openConnection("db.local");
        conn.reset();  // release early
        std::cout << "  end of scope\n";
    }

    std::cout << "\n2. shared_ptr\n";
    {
        auto config = std::make_shared<Resource>("config");
        std::cout << "  owners: " << config.use_count() << '\n';
        {
            auto another = config;
            std::cout << "  owners: " << config.use_count() << '\n';
        }
        std::cout << "  owners: " << config.use_count() << '\n';
        std::cout << "  end of scope\n";
    }

    std::cout << "\n3. weak_ptr breaks reference cycles\n";
    std::shared_ptr<Child> survivor;
    {
        auto parent = std::make_shared<Parent>("Rashid");
        auto child = std::make_shared<Child>("Ali");
        child->parent = parent;
        parent->children.push_back(child);
        child->whoIsMyParent();
        survivor = child;
        std::cout << "  end of scope\n";
    }  // the parent is freed because the child only holds a weak_ptr to it
    survivor->whoIsMyParent();

    std::cout << "\nEnd of main\n";
    return 0;
}
