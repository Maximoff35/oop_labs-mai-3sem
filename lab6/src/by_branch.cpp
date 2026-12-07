#include "by_branch.hpp"
#include "book_copy.hpp"
#include "branch.hpp"
#include <stdexcept>

ByBranch::ByBranch(int branch_id) 
    : branch_id_(branch_id) {
    if (branch_id_ <= 0) {
        throw std::invalid_argument("Invalid branch_id");
    }
}

bool ByBranch::matches(const BookCopy& book) const {
    auto branch = book.branch();
    return branch && branch_id_ == branch->id();
}