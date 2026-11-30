#pragma once

#include <map>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Book.h"
#include "Member.h"

// Thrown whenever a library rule is broken (unknown ID, limit reached, ...).
class LibraryError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// The Library owns its books and members (composition) and enforces the rules.
class Library {
public:
    int addBook(const std::string& title, const std::string& author, int year);
    int addStudent(const std::string& name);
    int addFaculty(const std::string& name);

    void issueBook(int bookId, int memberId);
    void returnBook(int bookId);

    std::vector<const Book*> search(const std::string& query) const;
    std::vector<const Book*> allBooks() const;

    static void printBooks(std::ostream& out, const std::vector<const Book*>& list);
    void printMembers(std::ostream& out) const;

private:
    Book& findBook(int id);
    Member& findMember(int id);

    std::map<int, Book> books;                       // kept sorted by ID
    std::map<int, std::unique_ptr<Member>> members;  // Student or Faculty, used through Member
    int nextBookId = 1;
    int nextMemberId = 100;
};
