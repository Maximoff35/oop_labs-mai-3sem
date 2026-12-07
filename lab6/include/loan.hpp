#pragma once

#include <string>
#include <memory>

class BookCopy;

class Loan final {
private:
    const int id_;
    std::weak_ptr<const BookCopy> book_;
    std::string reader_;
    int days_;
public:
    Loan(int id, std::weak_ptr<const BookCopy> book, std::string reader);
    
    int id() const;
    std::weak_ptr<const BookCopy> book() const;
    const std::string& reader() const;
    int days() const;

    void setReader(std::string reader);
};