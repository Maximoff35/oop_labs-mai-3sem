#include "product_criterion.hpp"
#include "product_tree.hpp"

#include <cstddef>
#include <iomanip>
#include <iostream>

namespace {

void print_selection(const ProductSelection& selection) {
    std::cout << selection.size() << '\n';
    for (std::size_t i = 0; i < selection.size(); ++i) {
        const auto product = selection.at(i).lock();
        if (!product) {
            std::cout << "<expired>\n";
            continue;
        }
        const auto price = product->price();
        std::cout << product->name() << ' ' << product->category() << ' ' << price / 100 << '.' << std::setfill('0') << std::setw(2) << price % 100 << std::setfill(' ') << '\n';
    }
}

}

int main() {
    ProductTree tree;
    tree.insert(Product{"Keyboard", "Peripherals", 120000});
    tree.insert(Product{"Cable", "Accessories", 35000});
    tree.insert(Product{"Desk", "Furniture", 250000});
    tree.insert(Product{"Lamp", "Lighting", 100000});
    tree.insert(Product{"Mouse", "Peripherals", 79000});
    std::cout << "All products, ascending by price (RUB)\n";
    print_selection(tree.in_order());
    const auto selection = tree.select(PriceBelow{100000});
    std::cout << "\nProducts below 1000 RUB\n";
    print_selection(selection);
    if (!tree.erase(Product{79000})) {
        std::cerr << "Could not erase the product\n";
        return 1;
    }
    std::cout << "\nThe same selection after erasing Mouse\n";
    print_selection(selection);
    return 0;
}