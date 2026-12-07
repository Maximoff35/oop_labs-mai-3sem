#include "library_queries.hpp"
#include "book_criterion.hpp"
#include "book_copy.hpp"
#include <algorithm>
#include <iterator>
#include <numeric>

LibraryQueries::LibraryQueries(const LibraryStorage& storage) 
    : storage_(storage) {}

std::weak_ptr<const Branch> LibraryQueries::findBranch(int id) const {
    return storage_.findBranch(id);
}

std::weak_ptr<const BookCopy> LibraryQueries::findBook(int id) const {
    return storage_.findBook(id);
}

const Loan* LibraryQueries::findLoan(int id) const {
    return storage_.findLoan(id);
}

std::vector<std::weak_ptr<const Branch>> LibraryQueries::allBranches() const {
    return storage_.allBranches();
}

std::vector<std::weak_ptr<const BookCopy>> LibraryQueries::allBooks() const {
    return storage_.allBooks();
}

LibraryStorage::LoanView LibraryQueries::allLoans() const {
    return storage_.allLoans();
}

std::vector<std::weak_ptr<const BookCopy>> LibraryQueries::search(const BookCriterion& criterion) const {
    std::vector<std::weak_ptr<const BookCopy>> res;
    std::ranges::copy_if(
        allBooks(),
        std::back_inserter(res),
        [&criterion](const auto& book_ptr) {
            auto book = book_ptr.lock();
            return book && criterion.matches(*book);
        }
    );
    return res;
}

std::size_t LibraryQueries::count(const BookCriterion& criterion) const {
    return std::ranges::count_if(
        allBooks(),
        [&criterion](const auto& book_ptr) {
            auto book = book_ptr.lock();
            return book && criterion.matches(*book);
        }
    );
}

long long LibraryQueries::sumPages() const {
    auto books = allBooks();
    return std::accumulate(
        books.begin(),
        books.end(),
        0LL,
        [](long long sum, const auto& book_ptr) {
            auto book = book_ptr.lock();
            if (book) {
                sum += book->pageCount();
            }
            return sum;
        }
    );
}

double LibraryQueries::averagePages() const {
    std::size_t count = std::ranges::count_if(
        allBooks(),
        [](const auto& book_ptr) {
            return !book_ptr.expired();
        }
    );
    if (count == 0) {
        return 0.0;
    } else {
        return static_cast<double>(sumPages()) / count;
    }
}

std::vector<std::weak_ptr<const BookCopy>> LibraryQueries::topN(std::size_t n) const {
    auto books = allBooks();
    std::erase_if(
        books, 
        [](const auto& book_ptr) {
            return book_ptr.expired();
        }
    );
    std::ranges::sort(
        books,
        [](const auto& left, const auto& right) {
            auto lt_book = left.lock();
            auto rt_book = right.lock();
            return ((lt_book->pageCount() > rt_book->pageCount()) || ((lt_book->pageCount() == rt_book->pageCount()) && (lt_book->id() < rt_book->id())));
        }
    );
    if (books.size() > n) {
        books.resize(n);
    }
    return books;
}