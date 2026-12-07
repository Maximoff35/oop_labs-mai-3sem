#pragma once

#include "library_storage.hpp"
#include <string>
#include <memory>
#include <cstddef>

class BookCriterion;

class LibraryCommands final {
private:
    LibraryStorage& storage_;
public:
    explicit LibraryCommands(LibraryStorage& storage);

    bool addBranch(int id, std::string name, std::string address);
    bool updateBranch(int id, std::string name, std::string address);

    bool removeBook(int id);
    bool removeBranch(int id);

    bool addBook(int branch_id, std::shared_ptr<BookCopy> book);
    bool updateBook(int id, std::string title, std::string author, int page_count);
    bool moveBook(int book_id, int target_branch_id);

    bool issueBook(int loan_id, int book_id, std::string reader);
    bool updateLoan(int id, std::string reader);
    bool returnBook(int loan_id);

    std::size_t deleteByCriterion(const BookCriterion& criterion);
};