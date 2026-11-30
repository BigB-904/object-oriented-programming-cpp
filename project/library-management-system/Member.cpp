#include "Member.h"

#include <algorithm>
#include <utility>

Member::Member(int id, std::string name) : id(id), name(std::move(name)) {}

void Member::borrow(int bookId) { borrowed.push_back(bookId); }

void Member::giveBack(int bookId) {
    borrowed.erase(std::remove(borrowed.begin(), borrowed.end(), bookId), borrowed.end());
}
