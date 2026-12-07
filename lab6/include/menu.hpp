#pragma once

#include "library_commands.hpp"
#include "library_queries.hpp"
#include "library_registries.hpp"

#include <iosfwd>
#include <string>
#include <vector>
#include <memory>

class Menu final {
private:
    LibraryCommands& commands_;
    const LibraryQueries& queries_;
    const BookRegistry& book_registry_;
    const CriterionRegistry& criterion_registry_;
    std::istream& in_;
    std::ostream& out_;
public:
    Menu(
        LibraryCommands& commands,
        const LibraryQueries& queries,
        const BookRegistry& book_registry,
        const CriterionRegistry& criterion_registry,
        std::istream& in,
        std::ostream& out
    );
    void run();
private:
    void branchesMenu();
    void booksMenu();
    void loansMenu();
    void statisticsMenu();

    void printBranch(const Branch& branch);
    void printBook(const BookCopy& book);
    void printBooks(const std::vector<std::weak_ptr<const BookCopy>>& books);
    void printLoan(const Loan& loan);

    std::string selectFactory(const std::vector<std::string>& names);
    std::unique_ptr<BookCriterion> selectCriterion();
};