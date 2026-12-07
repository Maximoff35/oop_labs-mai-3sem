#pragma once

#include "book_criterion.hpp"
#include <string>

class ByAuthor final : public BookCriterion {
private:
    std::string author_;
public:
    explicit ByAuthor(std::string author);
    bool matches(const BookCopy& book) const override;
};