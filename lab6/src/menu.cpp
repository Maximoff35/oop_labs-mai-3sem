#include "menu.hpp"
#include "input_utils.hpp"
#include "branch.hpp"
#include "book_copy.hpp"
#include "loan.hpp" 

#include <iostream>
#include <stdexcept>
#include <utility>
#include <cstddef>

Menu::Menu(
    LibraryCommands& commands,
    const LibraryQueries& queries,
    const BookRegistry& book_registry,
    const CriterionRegistry& criterion_registry,
    std::istream& in,
    std::ostream& out
)
    : commands_(commands), queries_(queries), book_registry_(book_registry), criterion_registry_(criterion_registry), in_(in), out_(out) {}

void Menu::run() {
    while (true) {
        out_ << "\n=== Library Management System ===\n"
             << "1. Branches\n"
             << "2. Books\n"
             << "3. Loans\n"
             << "4. Search and statistics\n"
             << "0. Exit\n"
             << "Select: ";
        try {
            int choice = readInt(in_);
            switch (choice) {
                case 1: {
                    branchesMenu();
                    break;
                }
                case 2: {
                    booksMenu();
                    break;
                }
                case 3: {
                    loansMenu();
                    break;
                }
                case 4: {
                    statisticsMenu();
                    break;
                }
                case 0: {
                    return;
                }
                default: {
                    out_ << "Invalid option\n";
                }
            }
        } catch (const std::invalid_argument& e) {
            if (!in_) {
                return;
            }
            out_ << "Error: " << e.what() << '\n';
        }
    }
}

void Menu::printBranch(const Branch& branch) {
    out_ << "ID: " << branch.id() << '\n'
         << "Name: " << branch.name() << '\n'
         << "Address: " << branch.address() << '\n'
         << "Books: " << branch.bookCount() << '\n';
}

void Menu::branchesMenu() {
    while (true) {
        out_ << "\n=== Branches ===\n"
             << "1. Add branch\n"
             << "2. Update branch\n"
             << "3. Remove branch\n"
             << "4. Find branch\n"
             << "5. Show all branches\n"
             << "0. Back\n"
             << "Select: ";
        try {
            int choice = readInt(in_);
            switch (choice) {
                case 1: {
                    out_ << "Enter id: ";
                    int id = readInt(in_);
                    out_ << "Enter name: ";
                    std::string name = readString(in_);
                    out_ << "Enter address: ";
                    std::string address = readString(in_);
                    if (commands_.addBranch(id, std::move(name), std::move(address))) {
                        out_ << "Branch added\n";
                    } else {
                        out_ << "Failed to add branch\n";
                    }
                    break;
                }
                case 2: {
                    out_ << "Enter id: ";
                    int id = readInt(in_);
                    out_ << "Enter new name: ";
                    std::string name = readString(in_);
                    out_ << "Enter new address: ";
                    std::string address = readString(in_);
                    if (commands_.updateBranch(id, std::move(name), std::move(address))) {
                        out_ << "Branch updated\n";
                    } else {
                        out_ << "Failed to update branch\n";
                    }
                    break;
                }
                case 3: {
                    out_ << "Enter id: ";
                    int id = readInt(in_);
                    if (commands_.removeBranch(id)) {
                        out_ << "Branch removed\n";
                    } else {
                        out_ << "Failed to remove branch\n";
                    }
                    break;
                }
                case 4: {
                    out_ << "Enter id: ";
                    int id = readInt(in_);
                    auto branch = queries_.findBranch(id).lock();
                    if (branch) {
                        printBranch(*branch);
                    } else {
                        out_ << "Failed to find branch\n";
                    }
                    break;
                }
                case 5: {
                    auto branches = queries_.allBranches();
                    for (const auto& branch_ptr : branches) {
                        const auto branch = branch_ptr.lock();
                        if (branch) {
                            printBranch(*branch);
                            out_ << '\n';
                        }
                    }
                    break;
                }
                case 0: {
                    return;
                }
                default: {
                    out_ << "Invalid option\n";
                }
            }
        } catch (const std::invalid_argument& e) {
            if (!in_) {
                throw;
            }
            out_ << "Error: " << e.what() << '\n';
        }
    }
}

void Menu::printBook(const BookCopy& book) {
    out_ << "ID: " << book.id() << '\n'
         << "Title: " << book.title() << '\n'
         << "Author: " << book.author() << '\n'
         << "Pages: " << book.pageCount() << '\n'
         << "Type: " << book.typeName() << '\n'
         << "Loan period: " << book.loanPeriodDays() << '\n';
    auto branch = book.branch();
    if (branch) {
        out_ << "Branch: " << branch->id() << '\n';
    }
}

std::string Menu::selectFactory(const std::vector<std::string>& names) {
    if (names.empty()) {
        throw std::invalid_argument("No registered factories");
    }
    for (std::size_t i = 0; i < names.size(); ++i) {
        out_ << i + 1 << ". " << names[i] << '\n';
    }
    out_ << "Select: ";
    int choice = readInt(in_);
    if ((choice <= 0) || (static_cast<std::size_t>(choice) > names.size())) {
        throw std::invalid_argument("Invalid factory");
    }
    return names[choice - 1];
}

void Menu::printBooks(const std::vector<std::weak_ptr<const BookCopy>>& books) {
    for (const auto& book_ptr : books) {
        const auto book = book_ptr.lock();
        if (book) {
            printBook(*book);
            out_ << '\n';
        }
    }
}

void Menu::booksMenu() {
    while (true) {
        out_ << "\n=== Books ===\n"
             << "1. Add book\n"
             << "2. Update book\n"
             << "3. Remove book\n"
             << "4. Move book\n"
             << "5. Find book\n"
             << "6. Show all books\n"
             << "0. Back\n"
             << "Select: ";
        try {
            int choice = readInt(in_);
            switch (choice) {
                case 1: {
                    out_ << "Select book type:\n";
                    auto type = selectFactory(book_registry_.names());
                    out_ << "Enter id: ";
                    int id = readInt(in_);
                    out_ << "Enter title: ";
                    std::string title = readString(in_);
                    out_ << "Enter author: ";
                    std::string author = readString(in_);
                    out_ << "Enter page count: ";
                    int page_count = readInt(in_);
                    out_ << "Enter branch id: ";
                    int branch_id = readInt(in_);
                    auto book = book_registry_.create(type, id, std::move(title), std::move(author), page_count);
                    if (commands_.addBook(branch_id, std::move(book))) {
                        out_ << "Book added\n";
                    } else {
                        out_ << "Failed to add book\n";
                    }
                    break;
                }
                case 2: {
                    out_ << "Enter id: ";
                    int id = readInt(in_);
                    out_ << "Enter new title: ";
                    std::string title = readString(in_);
                    out_ << "Enter new author: ";
                    std::string author = readString(in_);
                    out_ << "Enter new page count: ";
                    int page_count = readInt(in_);
                    if (commands_.updateBook(id, std::move(title), std::move(author), page_count)) {
                        out_ << "Book updated\n";
                    } else {
                        out_ << "Failed to update book\n";
                    }
                    break;
                }
                case 3: {
                    out_ << "Enter id: ";
                    int id = readInt(in_);
                    if (commands_.removeBook(id)) {
                        out_ << "Book removed\n";
                    } else {
                        out_ << "Failed to remove book\n";
                    }
                    break;
                }
                case 4: {
                    out_ << "Enter book id: ";
                    int id = readInt(in_);
                    out_ << "Enter target branch id: ";
                    int target_branch_id = readInt(in_);
                    if (commands_.moveBook(id, target_branch_id)) {
                        out_ << "Book moved\n";
                    } else {
                        out_ << "Failed to move book\n";
                    }
                    break;
                }
                case 5: {
                    out_ << "Enter id: ";
                    int id = readInt(in_);
                    auto book = queries_.findBook(id).lock();
                    if (book) {
                        printBook(*book);
                    } else {
                        out_ << "Failed to find book\n";
                    }
                    break;
                }
                case 6: {
                    printBooks(queries_.allBooks());
                    break;
                }
                case 0: {
                    return;
                }
                default: {
                    out_ << "Invalid option\n";
                }
            }
        } catch (const std::invalid_argument& e) {
            if (!in_) {
                throw;
            }
            out_ << "Error: " << e.what() << '\n';
        }
    }
}

void Menu::printLoan(const Loan& loan) {
    out_ << "ID: " << loan.id() << '\n'
         << "Reader: " << loan.reader() << '\n'
         << "Loan period: " << loan.days() << '\n';
    auto book = loan.book().lock();
    if (book) {
        out_ << "Book: id=" << book->id() << ", title='" << book->title() << "'\n";
    }
}

void Menu::loansMenu() {
    while (true) {
        out_ << "\n=== Loans ===\n"
             << "1. Issue book\n"
             << "2. Update loan\n"
             << "3. Return book\n"
             << "4. Find loan\n"
             << "5. Show all loans\n"
             << "0. Back\n"
             << "Select: ";
        try {
            int choice = readInt(in_);
            switch (choice) {
                case 1: {
                    out_ << "Enter loan id: ";
                    int loan_id = readInt(in_);
                    out_ << "Enter book id: ";
                    int book_id = readInt(in_);
                    out_ << "Enter reader: ";
                    std::string reader = readString(in_);
                    if (commands_.issueBook(loan_id, book_id, std::move(reader))) {
                        out_ << "Book issued\n";
                    } else {
                        out_ << "Failed to issue book\n";
                    }
                    break;
                }
                case 2: {
                    out_ << "Enter loan id: ";
                    int loan_id = readInt(in_);
                    out_ << "Enter new reader: ";
                    std::string reader = readString(in_);
                    if (commands_.updateLoan(loan_id, std::move(reader))) {
                        out_ << "Loan updated\n";
                    } else {
                        out_ << "Failed to update loan\n";
                    }
                    break;
                }
                case 3: {
                    out_ << "Enter loan id: ";
                    int loan_id = readInt(in_);
                    if (commands_.returnBook(loan_id)) {
                        out_ << "Book returned\n";
                    } else {
                        out_ << "Failed to return book\n";
                    }
                    break;
                }
                case 4: {
                    out_ << "Enter loan id: ";
                    int loan_id = readInt(in_);
                    const Loan* loan = queries_.findLoan(loan_id);
                    if (loan) {
                        printLoan(*loan);
                    } else {
                        out_ << "Failed to find loan\n";
                    }
                    break;
                }
                case 5: {
                    for (const auto& loan : queries_.allLoans()) {
                        printLoan(loan);
                        out_ << '\n';
                    }
                    break;
                }
                case 0: {
                    return;
                }
                default: {
                    out_ << "Invalid option\n";
                }
            }
        } catch (const std::invalid_argument& e) {
            if (!in_) {
                throw;
            }
            out_ << "Error: " << e.what() << '\n';
        }
    } 
}

std::unique_ptr<BookCriterion> Menu::selectCriterion() {
    out_ << "Select criterion:\n";
    auto type = selectFactory(criterion_registry_.names());
    auto criterion = criterion_registry_.create(type, in_, out_);
    if (!criterion) {
        throw std::invalid_argument("Failed to create criterion");
    }
    return criterion;
}

void Menu::statisticsMenu() {
    while (true) {
        out_ << "\n=== Search and statistics ===\n"
             << "1. Search books\n"
             << "2. Count books by criterion\n"
             << "3. Sum of pages\n"
             << "4. Average page count\n"
             << "5. Top N books\n"
             << "6. Delete books by criterion\n"
             << "0. Back\n"
             << "Select: ";
        try {
            int choice = readInt(in_);
            switch (choice) {
                case 1: {
                    auto criterion = selectCriterion();
                    printBooks(queries_.search(*criterion));
                    break;
                }
                case 2: {
                    auto criterion = selectCriterion();
                    out_ << "Count books by criterion: " << queries_.count(*criterion) << '\n';
                    break;
                }
                case 3: {
                    out_ << "Sum of pages: " << queries_.sumPages() << '\n';
                    break;
                }
                case 4: {
                    out_ << "Average page count: " << queries_.averagePages() << '\n';
                    break;
                }
                case 5: {
                    out_ << "Enter N: ";
                    int n = readInt(in_);
                    if (n < 0) {
                        throw std::invalid_argument("Invalid N");
                    }
                    printBooks(queries_.topN(static_cast<std::size_t>(n)));
                    break;
                }
                case 6: {
                    auto criterion = selectCriterion();
                    out_ << "Deleted: " << commands_.deleteByCriterion(*criterion) << '\n';
                    break;
                }
                case 0: {
                    return;
                }
                default: {
                    out_ << "Invalid option\n";
                }
            }
        } catch (const std::invalid_argument& e) {
            if (!in_) {
                throw;
            }
            out_ << "Error: " << e.what() << '\n';
        }
    }
}