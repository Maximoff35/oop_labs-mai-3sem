#pragma once

#include "book_criterion.hpp"

class ByBranch final : public BookCriterion {
private:
    int branch_id_;
public:
    explicit ByBranch(int branch_id);
    bool matches(const BookCopy& book) const override;
};