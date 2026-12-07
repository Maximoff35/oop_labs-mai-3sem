#include <gtest/gtest.h>

#include "branch.hpp"
#include "printed_book.hpp"

#include <memory>

TEST(BranchTest, BookOwnership) {
    auto first = std::make_shared<Branch>(1, "Central", "Moscow");
    auto second = std::make_shared<Branch>(2, "North", "Moscow");

    auto book = std::make_shared<PrintedBook>(1, "1984", "Orwell", 328);
    std::weak_ptr<BookCopy> weak = book;

    ASSERT_TRUE(first->addBook(book));

    EXPECT_EQ(first->bookCount(), 1u);
    EXPECT_EQ(book->branch(), first);
    EXPECT_EQ(first->findBook(1).lock(), book);

    EXPECT_FALSE(first->addBook(nullptr));
    EXPECT_FALSE(second->addBook(book));

    EXPECT_FALSE(first->addBook(
        std::make_shared<PrintedBook>(1, "Another", "Author", 100)
    ));

    book.reset();
    EXPECT_FALSE(weak.expired());

    auto extracted = first->removeBook(1);

    ASSERT_TRUE(extracted);
    EXPECT_FALSE(extracted->branch());
    EXPECT_EQ(first->bookCount(), 0u);
    EXPECT_TRUE(first->findBook(1).expired());

    ASSERT_TRUE(second->addBook(extracted));

    EXPECT_EQ(extracted->branch(), second);
    EXPECT_EQ(second->bookCount(), 1u);

    extracted.reset();
    second.reset();

    EXPECT_TRUE(weak.expired());
}