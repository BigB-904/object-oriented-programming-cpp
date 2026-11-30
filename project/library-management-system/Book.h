#pragma once

#include <string>

// A single book on the library's shelves.
class Book {
public:
    Book(int id, std::string title, std::string author, int year);

    int getId() const { return id; }
    const std::string& getTitle() const { return title; }
    const std::string& getAuthor() const { return author; }
    int getYear() const { return year; }
    bool isIssued() const { return issuedTo != 0; }
    int getIssuedTo() const { return issuedTo; }  // member ID, or 0 when on the shelf

    void issue(int memberId);
    void giveBack();

private:
    int id;
    std::string title;
    std::string author;
    int year;
    int issuedTo = 0;
};
