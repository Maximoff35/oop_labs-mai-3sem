#include <gtest/gtest.h>

#include "printed_book.hpp"
#include "electronic_book.hpp"
#include "loan.hpp"

#include <memory>
#include <stdexcept>

TEST(BookTest, Polymorphism) {
    std::shared_ptr<BookCopy> printed =
        std::make_shared<PrintedBook>(1, "1984", "Orwell", 328);

    std::shared_ptr<BookCopy> electronic =
        std::make_shared<ElectronicBook>(2, "Idiot", "Dostoevsky", 640);

    EXPECT_EQ(printed->typeName(), "Printed");
    EXPECT_EQ(electronic->typeName(), "Electronic");

    EXPECT_EQ(printed->loanPeriodDays(), 14);
    EXPECT_EQ(electronic->loanPeriodDays(), 30);

    Loan first(1, printed, "Alice");
    Loan second(2, electronic, "Bob");

    EXPECT_EQ(first.days(), 14);
    EXPECT_EQ(second.days(), 30);
}

TEST(BookTest, Validation) {
    EXPECT_THROW(
        PrintedBook(0, "1984", "Orwell", 328),
        std::invalid_argument
    );

    EXPECT_THROW(
        PrintedBook(1, "", "Orwell", 328),
        std::invalid_argument
    );

    EXPECT_THROW(
        PrintedBook(1, "1984", "", 328),
        std::invalid_argument
    );

    EXPECT_THROW(
        PrintedBook(1, "1984", "Orwell", 0),
        std::invalid_argument
    );

    PrintedBook book(1, "1984", "Orwell", 328);

    EXPECT_THROW(book.setTitle(""), std::invalid_argument);
    EXPECT_THROW(book.setAuthor(""), std::invalid_argument);
    EXPECT_THROW(book.setPageCount(-1), std::invalid_argument);

    EXPECT_EQ(book.title(), "1984");
    EXPECT_EQ(book.author(), "Orwell");
    EXPECT_EQ(book.pageCount(), 328);

    EXPECT_THROW(Loan(1, {}, "Alice"), std::invalid_argument);
}