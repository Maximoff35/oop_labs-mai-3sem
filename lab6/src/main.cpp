#include "library_registries.hpp"
#include "printed_book.hpp"
#include "electronic_book.hpp"
#include "by_author.hpp"
#include "by_branch.hpp"
#include "input_utils.hpp"
#include "library_storage.hpp"
#include "library_commands.hpp"
#include "library_queries.hpp"
#include "menu.hpp"

#include <iostream>
#include <utility>

template<typename T>
std::shared_ptr<BookCopy> makeBook(int id, std::string title, std::string author, int pages) {
    return std::make_shared<T>(id, std::move(title), std::move(author), pages);
}

int main() {
    BookRegistry book_registry;
    CriterionRegistry criterion_registry;

    book_registry.registerFactory("Printed", makeBook<PrintedBook>);
    book_registry.registerFactory("Electronic", makeBook<ElectronicBook>);

    criterion_registry.registerFactory(
        "By author",
        [](std::istream& in, std::ostream& out) {
            out << "Enter author: ";
            std::string author = readString(in);
            return std::make_unique<ByAuthor>(std::move(author));
        }
    );

    criterion_registry.registerFactory(
        "By branch",
        [](std::istream& in, std::ostream& out) {
            out << "Enter branch_id: ";
            return std::make_unique<ByBranch>(readInt(in));
        }
    );

    LibraryStorage storage;
    LibraryCommands commands(storage);
    LibraryQueries queries(storage);

    Menu menu(commands, queries, book_registry, criterion_registry, std::cin, std::cout);
    menu.run();

    return 0;
}