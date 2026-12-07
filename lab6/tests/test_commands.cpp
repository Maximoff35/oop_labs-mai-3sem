#include <gtest/gtest.h>

#include "library_storage.hpp"
#include "library_commands.hpp"
#include "library_queries.hpp"
#include "branch.hpp"
#include "printed_book.hpp"
#include "electronic_book.hpp"
#include "by_author.hpp"

#include <memory>

class CommandsTest : public ::testing::Test {
protected:
    LibraryStorage storage;
    LibraryCommands commands{storage};
    LibraryQueries queries{storage};
};

TEST_F(CommandsTest, CreateAndUpdate) {
    ASSERT_TRUE(commands.addBranch(1, "Central", "Moscow"));

    EXPECT_FALSE(commands.addBranch(1, "Duplicate", "Moscow"));
    EXPECT_FALSE(commands.addBranch(0, "Invalid", "Moscow"));

    ASSERT_TRUE(commands.updateBranch(1, "North", "Kazan"));

    auto branch = queries.findBranch(1).lock();

    ASSERT_TRUE(branch);
    EXPECT_EQ(branch->name(), "North");
    EXPECT_EQ(branch->address(), "Kazan");

    ASSERT_TRUE(commands.addBook(
        1, std::make_shared<PrintedBook>(1, "1984", "Orwell", 328)
    ));

    ASSERT_TRUE(commands.addBranch(2, "South", "Moscow"));

    EXPECT_FALSE(commands.addBook(
        2, std::make_shared<PrintedBook>(1, "Duplicate", "Author", 100)
    ));

    ASSERT_TRUE(commands.updateBook(1, "Animal Farm", "Orwell", 150));

    auto book = queries.findBook(1).lock();

    ASSERT_TRUE(book);
    EXPECT_EQ(book->title(), "Animal Farm");
    EXPECT_EQ(book->author(), "Orwell");
    EXPECT_EQ(book->pageCount(), 150);

    EXPECT_FALSE(commands.updateBook(1, "", "Orwell", 200));
    EXPECT_FALSE(commands.updateBook(99, "Book", "Author", 100));
    EXPECT_EQ(book->pageCount(), 150);
}

TEST_F(CommandsTest, LoanLifecycleAndMoveBook) {
    ASSERT_TRUE(commands.addBranch(1, "Central", "Moscow"));
    ASSERT_TRUE(commands.addBranch(2, "North", "Moscow"));

    ASSERT_TRUE(commands.addBook(
        1, std::make_shared<ElectronicBook>(1, "1984", "Orwell", 328)
    ));

    ASSERT_TRUE(commands.addBook(
        1, std::make_shared<PrintedBook>(2, "Idiot", "Dostoevsky", 640)
    ));

    ASSERT_TRUE(commands.issueBook(1, 1, "Alice"));

    EXPECT_FALSE(commands.issueBook(2, 1, "Bob"));
    EXPECT_FALSE(commands.issueBook(1, 2, "Bob"));
    EXPECT_FALSE(commands.issueBook(3, 99, "Bob"));

    ASSERT_TRUE(commands.updateLoan(1, "Bob"));

    const Loan* loan = queries.findLoan(1);

    ASSERT_NE(loan, nullptr);
    EXPECT_EQ(loan->reader(), "Bob");
    EXPECT_EQ(loan->days(), 30);

    auto book = queries.findBook(1).lock();

    ASSERT_TRUE(book);
    EXPECT_FALSE(commands.moveBook(1, 99));
    ASSERT_TRUE(commands.moveBook(1, 2));

    auto owner = book->branch();

    ASSERT_TRUE(owner);
    EXPECT_EQ(owner->id(), 2);
    EXPECT_EQ(queries.findBook(1).lock(), book);
    EXPECT_EQ(loan->book().lock(), book);

    ASSERT_TRUE(commands.returnBook(1));

    EXPECT_EQ(queries.findLoan(1), nullptr);
    EXPECT_FALSE(commands.returnBook(1));
    EXPECT_TRUE(commands.issueBook(2, 1, "Alice"));
}

TEST_F(CommandsTest, CascadeRemoval) {
    ASSERT_TRUE(commands.addBranch(1, "Central", "Moscow"));
    ASSERT_TRUE(commands.addBranch(2, "North", "Moscow"));

    ASSERT_TRUE(commands.addBook(
        1, std::make_shared<PrintedBook>(1, "Book1", "Author", 100)
    ));

    ASSERT_TRUE(commands.addBook(
        1, std::make_shared<PrintedBook>(2, "Book2", "Author", 200)
    ));

    ASSERT_TRUE(commands.addBook(
        2, std::make_shared<PrintedBook>(3, "Book3", "Author", 300)
    ));

    ASSERT_TRUE(commands.issueBook(1, 1, "Alice"));
    ASSERT_TRUE(commands.issueBook(2, 2, "Bob"));
    ASSERT_TRUE(commands.issueBook(3, 3, "Charlie"));

    auto held_book = queries.findBook(1).lock();

    ASSERT_TRUE(held_book);
    ASSERT_TRUE(commands.removeBook(1));

    EXPECT_TRUE(queries.findBook(1).expired());
    EXPECT_EQ(queries.findLoan(1), nullptr);
    EXPECT_FALSE(held_book->branch());

    ASSERT_TRUE(commands.removeBranch(1));

    EXPECT_TRUE(queries.findBranch(1).expired());
    EXPECT_TRUE(queries.findBook(2).expired());
    EXPECT_EQ(queries.findLoan(2), nullptr);

    EXPECT_FALSE(queries.findBranch(2).expired());
    EXPECT_FALSE(queries.findBook(3).expired());
    EXPECT_NE(queries.findLoan(3), nullptr);
}

TEST_F(CommandsTest, DeleteByCriterion) {
    ASSERT_TRUE(commands.addBranch(1, "Central", "Moscow"));

    ASSERT_TRUE(commands.addBook(
        1, std::make_shared<PrintedBook>(1, "1984", "Orwell", 328)
    ));

    ASSERT_TRUE(commands.addBook(
        1, std::make_shared<PrintedBook>(2, "Animal Farm", "Orwell", 150)
    ));

    ASSERT_TRUE(commands.addBook(
        1, std::make_shared<PrintedBook>(3, "Idiot", "Dostoevsky", 640)
    ));

    ASSERT_TRUE(commands.issueBook(1, 1, "Alice"));

    EXPECT_EQ(commands.deleteByCriterion(ByAuthor("Orwell")), 2u);

    EXPECT_TRUE(queries.findBook(1).expired());
    EXPECT_TRUE(queries.findBook(2).expired());
    EXPECT_FALSE(queries.findBook(3).expired());

    EXPECT_EQ(queries.findLoan(1), nullptr);

    EXPECT_EQ(commands.deleteByCriterion(ByAuthor("Orwell")), 0u);
    EXPECT_EQ(queries.allBooks().size(), 1u);
}