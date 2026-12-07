#pragma once

#include "library_storage.hpp"
#include <memory>
#include <vector>
#include <cstddef>

class BookCriterion;

class LibraryQueries final {
private:
    const LibraryStorage& storage_;
public:
    explicit LibraryQueries(const LibraryStorage& storage);

    std::weak_ptr<const Branch> findBranch(int id) const;
    std::weak_ptr<const BookCopy> findBook(int id) const;
    const Loan* findLoan(int id) const;

    std::vector<std::weak_ptr<const Branch>> allBranches() const;
    std::vector<std::weak_ptr<const BookCopy>> allBooks() const;
    LibraryStorage::LoanView allLoans() const;

    std::vector<std::weak_ptr<const BookCopy>> search(const BookCriterion& criterion) const;
    std::size_t count(const BookCriterion& criterion) const;
    long long sumPages() const;

    double averagePages() const;
    std::vector<std::weak_ptr<const BookCopy>> topN(std::size_t n) const;
};