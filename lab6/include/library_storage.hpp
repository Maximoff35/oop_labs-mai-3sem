#pragma once

#include "loan.hpp"
#include <memory>
#include <map>
#include <vector>
#include <ranges>

class BookCopy;
class Branch;

class LibraryStorage final {
private:
    std::map<int, std::shared_ptr<Branch>> branches_;
    std::map<int, std::weak_ptr<BookCopy>> books_;
    std::map<int, Loan> loans_;
public:
    LibraryStorage() = default;
    LibraryStorage(const LibraryStorage&) = delete;
    LibraryStorage& operator=(const LibraryStorage&) = delete;

    bool addBranch(std::shared_ptr<Branch> branch);
    bool registerBook(const std::shared_ptr<BookCopy>& book);
    bool addLoan(Loan loan);

    std::weak_ptr<Branch> findBranch(int id);
    std::weak_ptr<const Branch> findBranch(int id) const;

    std::weak_ptr<BookCopy> findBook(int id);
    std::weak_ptr<const BookCopy> findBook(int id) const;

    Loan* findLoan(int id);
    const Loan* findLoan(int id) const;

    bool removeBranch(int id);
    bool unregisterBook(int id);
    bool removeLoan(int id);

    std::vector<std::weak_ptr<const Branch>> allBranches() const;
    std::vector<std::weak_ptr<const BookCopy>> allBooks() const;
    
    using LoanView = std::ranges::values_view<std::ranges::ref_view<const std::map<int, Loan>>>;
    LoanView allLoans() const;
};