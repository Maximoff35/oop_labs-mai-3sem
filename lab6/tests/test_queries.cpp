#include <gtest/gtest.h>

#include "library_storage.hpp"
#include "library_commands.hpp"
#include "library_queries.hpp"
#include "printed_book.hpp"
#include "electronic_book.hpp"
#include "by_author.hpp"
#include "by_branch.hpp"

#include <memory>

class QueriesTest : public ::testing::Test {
protected:
    LibraryStorage storage;
    LibraryCommands commands{storage};
    LibraryQueries queries{storage};

    void SetUp() override {
        ASSERT_TRUE(commands.addBranch(1, "Central", "Moscow"));
        ASSERT_TRUE(commands.addBranch(2, "North", "Moscow"));

        ASSERT_TRUE(commands.addBook(
            1, std::make_shared<PrintedBook>(1, "Book1", "AuthorA", 100)
        ));

        ASSERT_TRUE(commands.addBook(
            1, std::make_shared<ElectronicBook>(2, "Book2", "AuthorB", 300)
        ));

        ASSERT_TRUE(commands.addBook(
            2, std::make_shared<PrintedBook>(3, "Book3", "AuthorA", 300)
        ));
    }
};

TEST_F(QueriesTest, SearchAndCount) {
    auto result = queries.search(ByAuthor("AuthorA"));

    ASSERT_EQ(result.size(), 2u);
    ASSERT_FALSE(result[0].expired());
    ASSERT_FALSE(result[1].expired());

    EXPECT_EQ(result[0].lock()->id(), 1);
    EXPECT_EQ(result[1].lock()->id(), 3);

    EXPECT_EQ(queries.count(ByAuthor("AuthorA")), 2u);
    EXPECT_EQ(queries.count(ByAuthor("Unknown")), 0u);

    auto branch_books = queries.search(ByBranch(1));

    ASSERT_EQ(branch_books.size(), 2u);
    EXPECT_EQ(branch_books[0].lock()->id(), 1);
    EXPECT_EQ(branch_books[1].lock()->id(), 2);

    EXPECT_EQ(queries.count(ByBranch(2)), 1u);
    EXPECT_TRUE(queries.search(ByBranch(99)).empty());
}

TEST_F(QueriesTest, StatisticsAndTopN) {
    EXPECT_EQ(queries.sumPages(), 700LL);
    EXPECT_DOUBLE_EQ(queries.averagePages(), 700.0 / 3.0);

    auto top = queries.topN(2);

    ASSERT_EQ(top.size(), 2u);
    ASSERT_FALSE(top[0].expired());
    ASSERT_FALSE(top[1].expired());

    EXPECT_EQ(top[0].lock()->id(), 2);
    EXPECT_EQ(top[1].lock()->id(), 3);

    EXPECT_TRUE(queries.topN(0).empty());
    EXPECT_EQ(queries.topN(100).size(), 3u);

    LibraryStorage empty_storage;
    LibraryQueries empty_queries(empty_storage);

    EXPECT_EQ(empty_queries.sumPages(), 0LL);
    EXPECT_DOUBLE_EQ(empty_queries.averagePages(), 0.0);
    EXPECT_TRUE(empty_queries.topN(10).empty());
}