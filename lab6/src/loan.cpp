#include "loan.hpp"
#include "book_copy.hpp"
#include <utility>
#include <stdexcept>

Loan::Loan(int id, std::weak_ptr<const BookCopy> book, std::string reader) 
    : id_(id), book_(std::move(book)), reader_(std::move(reader)) {
    if (id_ <= 0) {
        throw std::invalid_argument("Invalid id");
    }
    if (reader_.empty()) {
        throw std::invalid_argument("Invalid reader");
    }
    auto ptr = book_.lock();
    if (!ptr) {
        throw std::invalid_argument("Invalid book");
    }
    days_ = ptr->loanPeriodDays();
}

int Loan::id() const {
    return id_;
}

std::weak_ptr<const BookCopy> Loan::book() const {
    return book_;
}

const std::string& Loan::reader() const {
    return reader_;
}

int Loan::days() const {
    return days_;
}

void Loan::setReader(std::string reader) {
    if (reader.empty()) {
        throw std::invalid_argument("Invalid reader");
    }
    reader_ = std::move(reader);
}