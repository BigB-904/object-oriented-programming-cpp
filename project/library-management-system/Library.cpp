#include "Library.h"

#include <cctype>
#include <iomanip>

namespace {

std::string toLower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

}  // namespace

int Library::addBook(const std::string& title, const std::string& author, int year) {
    if (title.empty() || author.empty()) throw LibraryError("title and author are required");
    int id = nextBookId++;
    books.emplace(id, Book(id, title, author, year));
    return id;
}

int Library::addStudent(const std::string& name) {
    int id = nextMemberId++;
    members[id] = std::make_unique<StudentMember>(id, name);
    return id;
}

int Library::addFaculty(const std::string& name) {
    int id = nextMemberId++;
    members[id] = std::make_unique<FacultyMember>(id, name);
    return id;
}

Book& Library::findBook(int id) {
    auto it = books.find(id);
    if (it == books.end()) throw LibraryError("no book with ID " + std::to_string(id));
    return it->second;
}

Member& Library::findMember(int id) {
    auto it = members.find(id);
    if (it == members.end()) throw LibraryError("no member with ID " + std::to_string(id));
    return *it->second;
}

void Library::issueBook(int bookId, int memberId) {
    Book& book = findBook(bookId);
    Member& member = findMember(memberId);
    if (book.isIssued()) throw LibraryError("\"" + book.getTitle() + "\" is already issued");
    if (!member.canBorrow()) {
        throw LibraryError(member.getName() + " has reached the " + member.type() + " limit of " +
                           std::to_string(member.maxBooks()) + " books");
    }
    book.issue(memberId);
    member.borrow(bookId);
}

void Library::returnBook(int bookId) {
    Book& book = findBook(bookId);
    if (!book.isIssued()) throw LibraryError("\"" + book.getTitle() + "\" is not issued");
    findMember(book.getIssuedTo()).giveBack(bookId);
    book.giveBack();
}

std::vector<const Book*> Library::search(const std::string& query) const {
    const std::string q = toLower(query);
    std::vector<const Book*> found;
    for (const auto& entry : books) {
        const Book& book = entry.second;
        if (toLower(book.getTitle()).find(q) != std::string::npos ||
            toLower(book.getAuthor()).find(q) != std::string::npos) {
            found.push_back(&book);
        }
    }
    return found;
}

std::vector<const Book*> Library::allBooks() const {
    std::vector<const Book*> list;
    for (const auto& entry : books) list.push_back(&entry.second);
    return list;
}

void Library::printBooks(std::ostream& out, const std::vector<const Book*>& list) {
    if (list.empty()) {
        out << "  No books found.\n";
        return;
    }
    out << "  " << std::left << std::setw(4) << "ID" << std::setw(31) << "Title" << std::setw(21) << "Author"
        << std::setw(6) << "Year" << "Status\n";
    out << "  " << std::string(76, '-') << '\n';
    for (const Book* b : list) {
        out << "  " << std::setw(4) << b->getId() << std::setw(31) << b->getTitle() << std::setw(21) << b->getAuthor()
            << std::setw(6) << b->getYear();
        if (b->isIssued()) out << "issued to " << b->getIssuedTo();
        else out << "available";
        out << '\n';
    }
}

void Library::printMembers(std::ostream& out) const {
    out << "  " << std::left << std::setw(6) << "ID" << std::setw(20) << "Name" << std::setw(10) << "Type"
        << "Borrowed\n";
    out << "  " << std::string(46, '-') << '\n';
    for (const auto& entry : members) {
        const Member& m = *entry.second;
        out << "  " << std::setw(6) << m.getId() << std::setw(20) << m.getName() << std::setw(10) << m.type()
            << m.getBorrowed().size() << " / " << m.maxBooks() << '\n';
    }
}
