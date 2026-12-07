#include <gtest/gtest.h>

#include "by_author.hpp"
#include "by_branch.hpp"
#include "printed_book.hpp"
#include "branch.hpp"

#include <memory>
#include <stdexcept>

TEST(CriteriaTest, MatchByAuthorAndBranch) {
    auto branch = std::make_shared<Branch>(1, "Central", "Moscow");
    auto book = std::make_shared<PrintedBook>(1, "1984", "Orwell", 328);

    EXPECT_TRUE(ByAuthor("Orwell").matches(*book));
    EXPECT_FALSE(ByAuthor("Dostoevsky").matches(*book));

    EXPECT_FALSE(ByBranch(1).matches(*book));

    ASSERT_TRUE(branch->addBook(book));

    EXPECT_TRUE(ByBranch(1).matches(*book));
    EXPECT_FALSE(ByBranch(2).matches(*book));

    EXPECT_THROW(ByAuthor(""), std::invalid_argument);
    EXPECT_THROW(ByBranch(0), std::invalid_argument);
}