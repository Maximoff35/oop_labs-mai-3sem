#include "library_storage.hpp"
#include "branch.hpp"
#include "book_copy.hpp"
#include <utility>
#include <algorithm>
#include <iterator>

bool LibraryStorage::addBranch(std::shared_ptr<Branch> branch) {
    if (!branch) {
        return false;
    }
    int id = branch->id();
    auto [it, inserted] = branches_.emplace(id, std::move(branch));
    return inserted;
}

bool LibraryStorage::registerBook(const std::shared_ptr<BookCopy>& book) {
    if (!book) {
        return false;
    }
    int id = book->id();
    auto [it, inserted] = books_.emplace(id, book);
    return inserted;
}

bool LibraryStorage::addLoan(Loan loan) {
    return loans_.emplace(loan.id(), std::move(loan)).second;
}

std::weak_ptr<Branch> LibraryStorage::findBranch(int id) {
    auto it = branches_.find(id);
    if (it == branches_.end()) {
        return {};
    }
    return it->second;
}

std::weak_ptr<const Branch> LibraryStorage::findBranch(int id) const {
    auto it = branches_.find(id);
    if (it == branches_.end()) {
        return {};
    }
    return it->second;
}

std::weak_ptr<BookCopy> LibraryStorage::findBook(int id) {
    auto it = books_.find(id);
    if (it == books_.end()) {
        return {};
    }
    return it->second;
}

std::weak_ptr<const BookCopy> LibraryStorage::findBook(int id) const {
    auto it = books_.find(id);
    if (it == books_.end()) {
        return {};
    }
    return it->second;
}

Loan* LibraryStorage::findLoan(int id) {
    auto it = loans_.find(id);
    if (it == loans_.end()) {
        return nullptr;
    }
    return &(it->second);
}

const Loan* LibraryStorage::findLoan(int id) const {
    auto it = loans_.find(id);
    if (it == loans_.end()) {
        return nullptr;
    }
    return &(it->second);
}

bool LibraryStorage::removeBranch(int id) {
    return branches_.erase(id) != 0;
}

bool LibraryStorage::unregisterBook(int id) {
    return books_.erase(id) != 0;
}

bool LibraryStorage::removeLoan(int id) {
    return loans_.erase(id) != 0;
}

std::vector<std::weak_ptr<const Branch>> LibraryStorage::allBranches() const {
    std::vector<std::weak_ptr<const Branch>> res;
    res.reserve(branches_.size());
    std::transform(branches_.begin(), branches_.end(), std::back_inserter(res), 
        [](const auto& entry) -> std::weak_ptr<const Branch> {return entry.second;}
    );
    return res;
}

std::vector<std::weak_ptr<const BookCopy>> LibraryStorage::allBooks() const {
    std::vector<std::weak_ptr<const BookCopy>> res;
    res.reserve(books_.size());
    std::transform(books_.begin(), books_.end(), std::back_inserter(res), 
        [](const auto& entry) -> std::weak_ptr<const BookCopy> {return entry.second;}
    );
    return res;
}

LibraryStorage::LoanView LibraryStorage::allLoans() const {
    return std::views::values(loans_);
}
