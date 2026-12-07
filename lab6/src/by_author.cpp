#include "by_author.hpp"
#include "book_copy.hpp"
#include <stdexcept>
#include <utility>

ByAuthor::ByAuthor(std::string author)
    : author_(std::move(author)) {
    if (author_.empty()) {
        throw std::invalid_argument("Invalid author");
    }
}

bool ByAuthor::matches(const BookCopy& book) const {
    return book.author() == author_;
}