#include "library_commands.hpp"
#include "branch.hpp"
#include "book_criterion.hpp"
#include "book_copy.hpp"

#include <memory>
#include <utility>
#include <vector>
#include <algorithm>

LibraryCommands::LibraryCommands(LibraryStorage& storage) 
    : storage_(storage) {}

bool LibraryCommands::addBranch(int id, std::string name, std::string address) {
    if ((id <= 0) || (name.empty()) || (address.empty())) {
        return false;
    }
    auto branch = std::make_shared<Branch>(id, std::move(name), std::move(address));
    return storage_.addBranch(std::move(branch));
}

bool LibraryCommands::updateBranch(int id, std::string name, std::string address) {
    if ((id <= 0) || (name.empty()) || (address.empty())) {
        return false;
    }
    auto branch = storage_.findBranch(id).lock();
    if (!branch) {
        return false;
    }
    branch->setName(std::move(name));
    branch->setAddress(std::move(address));
    return true;
}

bool LibraryCommands::removeBook(int id) {
    auto book = storage_.findBook(id).lock();
    if (!book) {
        return false;
    }
    auto owner = book->branch();
    if (!owner) {
        return false;
    }
    auto branch = storage_.findBranch(owner->id()).lock();
    if (!branch) {
        return false;
    }
    std::vector<int> loan_ids;
    for (const auto& loan : storage_.allLoans()) {
        auto loan_book = loan.book().lock();
        if (loan_book == book) {
            loan_ids.push_back(loan.id());
        }
    }
    if (!branch->removeBook(id)) {
        return false;
    }
    for (int loan_id : loan_ids) {
        storage_.removeLoan(loan_id);
    }
    storage_.unregisterBook(id);
    return true;
}

bool LibraryCommands::removeBranch(int id) {
    auto branch = storage_.findBranch(id).lock();
    if (!branch) {
        return false;
    }
    std::vector<int> book_ids;
    for (const auto& book_weak : storage_.allBooks()) {
        const auto book = book_weak.lock();
        if (book && (book->branch() == branch)) {
            book_ids.push_back(book->id());
        }
    }
    for (int book_id : book_ids) {
        if (!removeBook(book_id)) {
            return false;
        }
    }
    return storage_.removeBranch(id);
}

bool LibraryCommands::addBook(int branch_id, std::shared_ptr<BookCopy> book) {
    if (!book) {
        return false;
    }
    auto branch = storage_.findBranch(branch_id).lock();
    if (!branch) {
        return false;
    }
    if (!storage_.registerBook(book)) {
        return false;
    }
    if (!branch->addBook(book)) {
        storage_.unregisterBook(book->id());
        return false;
    }
    return true;
}

bool LibraryCommands::updateBook(int id, std::string title, std::string author, int page_count) {
    if ((id <= 0) || (title.empty()) || (author.empty()) || (page_count <= 0)) {
        return false;
    }
    auto book = storage_.findBook(id).lock();
    if (!book) {
        return false;
    }
    book->setTitle(std::move(title));
    book->setAuthor(std::move(author));
    book->setPageCount(page_count);
    return true;
}

bool LibraryCommands::moveBook(int book_id, int target_branch_id) {
    auto book = storage_.findBook(book_id).lock();
    if (!book) {
        return false;
    }
    auto owner = book->branch();
    if (!owner) {
        return false;
    }
    auto branch = storage_.findBranch(owner->id()).lock();
    if (!branch) {
        return false;
    }
    auto target_branch = storage_.findBranch(target_branch_id).lock();
    if (!target_branch) {
        return false;
    }
    if (owner->id() == target_branch_id) {
        return true;
    }
    auto extracted = branch->removeBook(book_id);
    if (!extracted) {
        return false;
    }
    if (!target_branch->addBook(extracted)) {
        branch->addBook(extracted);
        return false;
    }
    return true;
}

bool LibraryCommands::issueBook(int loan_id, int book_id, std::string reader) {
    if ((loan_id <= 0) || (book_id <= 0) || (reader.empty())) {
        return false;
    }
    auto book = storage_.findBook(book_id).lock();
    if (!book) {
        return false;
    }
    auto owner = book->branch();
    if (!owner) {
        return false;
    }
    bool already_issued = std::ranges::any_of(storage_.allLoans(), [&book](const Loan& loan) {return loan.book().lock() == book;});
    if (already_issued) {
        return false;
    }
    Loan loan{loan_id, book, std::move(reader)};
    return storage_.addLoan(std::move(loan));
}

bool LibraryCommands::updateLoan(int id, std::string reader) {
    if ((id <= 0) || (reader.empty())) {
        return false;
    }
    auto loan = storage_.findLoan(id);
    if (!loan) {
        return false;
    }
    loan->setReader(std::move(reader));
    return true;
}

bool LibraryCommands::returnBook(int loan_id) {
    if (loan_id <= 0) return false;
    return storage_.removeLoan(loan_id);
}

std::size_t LibraryCommands::deleteByCriterion(const BookCriterion& criterion) {
    std::size_t count = 0;
    for (const auto& book_ptr : storage_.allBooks()) {
        auto book = book_ptr.lock();
        if (book && criterion.matches(*book)) {
            if (removeBook(book->id())) {
                ++count;
            }
        }
    }
    return count;
}