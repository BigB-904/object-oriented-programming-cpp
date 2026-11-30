// Library Management System: a menu-driven console project that ties the
// OOP concepts together:
//   classes & encapsulation  - Book, Member and Library guard their own data
//   inheritance              - StudentMember and FacultyMember extend Member
//   polymorphism             - each member type has its own borrowing limit
//   composition              - the Library owns its books and members
//   smart pointers           - members are stored as std::unique_ptr<Member>
//   exceptions               - every broken rule throws a LibraryError
#include <iostream>
#include <limits>
#include <string>

#include "Library.h"

namespace {

bool readInt(const std::string& prompt, int& value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return true;
        }
        if (std::cin.eof()) return false;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Please enter a number.\n";
    }
}

bool readLine(const std::string& prompt, std::string& line) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, line));
}

void addSampleData(Library& library) {
    library.addBook("The C++ Programming Language", "Bjarne Stroustrup", 2013);
    library.addBook("Effective Modern C++", "Scott Meyers", 2014);
    library.addBook("Clean Code", "Robert C. Martin", 2008);
    library.addBook("Design Patterns", "Erich Gamma et al.", 1994);
    library.addBook("Introduction to Algorithms", "Thomas H. Cormen", 2009);
    library.addBook("Operating System Concepts", "Abraham Silberschatz", 2018);
    library.addBook("Modern Operating Systems", "Andrew S. Tanenbaum", 2014);

    library.addStudent("Ayesha Malik");
    library.addStudent("Hamza Iqbal");
    library.addFaculty("Dr. Kamran Ali");
}

void showMenu() {
    std::cout << "\n========= Library Management System =========\n"
                 "  1. List all books        4. List members\n"
                 "  2. Search books          5. Issue a book\n"
                 "  3. Add a book            6. Return a book\n"
                 "  0. Exit\n";
}

}  // namespace

int main() {
    Library library;
    addSampleData(library);

    while (true) {
        showMenu();
        int choice;
        if (!readInt("Choose an option: ", choice)) break;

        try {
            switch (choice) {
                case 1:
                    Library::printBooks(std::cout, library.allBooks());
                    break;
                case 2: {
                    std::string query;
                    if (!readLine("Title or author contains: ", query)) return 0;
                    Library::printBooks(std::cout, library.search(query));
                    break;
                }
                case 3: {
                    std::string title, author;
                    int year;
                    if (!readLine("Title: ", title) || !readLine("Author: ", author) || !readInt("Year: ", year))
                        return 0;
                    std::cout << "  Added with ID " << library.addBook(title, author, year) << '\n';
                    break;
                }
                case 4:
                    library.printMembers(std::cout);
                    break;
                case 5: {
                    int bookId, memberId;
                    if (!readInt("Book ID: ", bookId) || !readInt("Member ID: ", memberId)) return 0;
                    library.issueBook(bookId, memberId);
                    std::cout << "  Book issued.\n";
                    break;
                }
                case 6: {
                    int bookId;
                    if (!readInt("Book ID: ", bookId)) return 0;
                    library.returnBook(bookId);
                    std::cout << "  Book returned.\n";
                    break;
                }
                case 0:
                    std::cout << "Goodbye!\n";
                    return 0;
                default:
                    std::cout << "  Unknown option.\n";
            }
        } catch (const LibraryError& e) {
            std::cout << "  Error: " << e.what() << '\n';
        }
    }
    std::cout << '\n';
    return 0;
}
