#pragma once

#include <cstddef>
#include <string>
#include <vector>

// Abstract base class for anyone who can borrow books.
// Each kind of member decides its own borrowing limit (polymorphism).
class Member {
public:
    Member(int id, std::string name);
    virtual ~Member() = default;

    virtual std::size_t maxBooks() const = 0;
    virtual std::string type() const = 0;

    int getId() const { return id; }
    const std::string& getName() const { return name; }
    const std::vector<int>& getBorrowed() const { return borrowed; }
    bool canBorrow() const { return borrowed.size() < maxBooks(); }

    void borrow(int bookId);
    void giveBack(int bookId);

private:
    int id;
    std::string name;
    std::vector<int> borrowed;  // IDs of the books this member has
};

class StudentMember : public Member {
public:
    using Member::Member;  // inherit the constructor
    std::size_t maxBooks() const override { return 3; }
    std::string type() const override { return "Student"; }
};

class FacultyMember : public Member {
public:
    using Member::Member;
    std::size_t maxBooks() const override { return 10; }
    std::string type() const override { return "Faculty"; }
};
