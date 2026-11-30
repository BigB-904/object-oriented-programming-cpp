#include "Book.h"

#include <utility>

Book::Book(int id, std::string title, std::string author, int year)
    : id(id), title(std::move(title)), author(std::move(author)), year(year) {}

void Book::issue(int memberId) { issuedTo = memberId; }

void Book::giveBack() { issuedTo = 0; }
