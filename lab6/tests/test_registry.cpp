#include <gtest/gtest.h>

#include "factory_registry.hpp"
#include "library_registries.hpp"
#include "library_storage.hpp"
#include "library_commands.hpp"
#include "library_queries.hpp"
#include "input_utils.hpp"
#include "menu.hpp"

#include <sstream>
#include <memory>
#include <string>
#include <vector>
#include <utility>
#include <stdexcept>

TEST(RegistryTest, RegistrationAndCreation) {
    FactoryRegistry<int, int> registry;

    EXPECT_TRUE(registry.names().empty());

    EXPECT_TRUE(registry.registerFactory("Double", [](int x) {
        return x * 2;
    }));

    EXPECT_TRUE(registry.registerFactory("Increment", [](int x) {
        return x + 1;
    }));

    EXPECT_FALSE(registry.registerFactory("Double", [](int x) {
        return x;
    }));

    EXPECT_FALSE(registry.registerFactory("", [](int x) {
        return x;
    }));

    EXPECT_FALSE(registry.registerFactory("Empty", {}));

    EXPECT_EQ(registry.create("Double", 5), 10);
    EXPECT_EQ(registry.create("Increment", 5), 6);

    EXPECT_EQ(
        registry.names(),
        (std::vector<std::string>{"Double", "Increment"})
    );

    EXPECT_THROW(
        registry.create("Unknown", 5),
        std::invalid_argument
    );
}

namespace {

class AudioBook final : public BookCopy {
public:
    using BookCopy::BookCopy;

    int loanPeriodDays() const override {
        return 7;
    }

    std::string typeName() const override {
        return "Audio";
    }
};

class ByTitle final : public BookCriterion {
private:
    std::string title_;

public:
    explicit ByTitle(std::string title)
        : title_(std::move(title)) {}

    bool matches(const BookCopy& book) const override {
        return book.title() == title_;
    }
};

}

TEST(RegistryTest, ExtendMenuWithoutModification) {
    BookRegistry book_registry;
    CriterionRegistry criterion_registry;

    ASSERT_TRUE(book_registry.registerFactory(
        "Audio",
        [](int id, std::string title, std::string author, int pages) {
            return std::make_shared<AudioBook>(
                id, std::move(title), std::move(author), pages
            );
        }
    ));

    ASSERT_TRUE(criterion_registry.registerFactory(
        "By title",
        [](std::istream& in, std::ostream& out) {
            out << "Enter title: ";
            return std::make_unique<ByTitle>(readString(in));
        }
    ));

    LibraryStorage storage;
    LibraryCommands commands(storage);
    LibraryQueries queries(storage);

    ASSERT_TRUE(commands.addBranch(1, "Central", "Moscow"));

    std::istringstream input(
        "bad\n"
        "2\n"
        "1\n"
        "1\n"
        "10\n"
        "Audio title\n"
        "Author\n"
        "100\n"
        "1\n"
        "0\n"
        "3\n"
        "1\n"
        "5\n"
        "10\n"
        "Reader\n"
        "0\n"
        "4\n"
        "2\n"
        "1\n"
        "Audio title\n"
        "0\n"
        "0\n"
    );

    std::ostringstream output;

    Menu menu(
        commands,
        queries,
        book_registry,
        criterion_registry,
        input,
        output
    );

    menu.run();

    auto book = queries.findBook(10).lock();

    ASSERT_TRUE(book);
    EXPECT_EQ(book->typeName(), "Audio");
    EXPECT_EQ(book->loanPeriodDays(), 7);

    const Loan* loan = queries.findLoan(5);

    ASSERT_NE(loan, nullptr);
    EXPECT_EQ(loan->days(), 7);

    EXPECT_NE(output.str().find("Book added"), std::string::npos);
    EXPECT_NE(output.str().find("Book issued"), std::string::npos);
    EXPECT_NE(output.str().find("Count books by criterion: 1"),
              std::string::npos);
    EXPECT_NE(output.str().find("Error: Invalid integer"),
              std::string::npos);
}