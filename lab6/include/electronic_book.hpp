#pragma once

#include "book_copy.hpp"

class ElectronicBook final : public BookCopy {
public:
    using BookCopy::BookCopy;
    int loanPeriodDays() const override;
    std::string typeName() const override;
};