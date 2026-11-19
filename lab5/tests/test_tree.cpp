#include "product_tree.hpp"

#include <gtest/gtest.h>
#include <utility>
#include <initializer_list>

namespace {

void expect_prices(const ProductSelection& selection, std::initializer_list<Product::Price> expected) {
    ASSERT_EQ(selection.size(), expected.size());
    std::size_t index = 0;
    for (const auto price : expected) {
        const auto product = selection.at(index).lock();
        ASSERT_TRUE(product) << "Index: " << index;
        EXPECT_EQ(product->price(), price) << "Index: " << index;
        ++index;
    }
}

}

TEST(ProductTreeTest, InsertDuplicatePrice) {
    ProductTree tree;
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_TRUE(tree.insert(Product{"Mouse", "Peripherals", 79000}));
    EXPECT_FALSE(tree.insert(Product{"Lamp", "Lighting", 79000}));
    EXPECT_EQ(tree.size(), 1u);
}

TEST(ProductTreeTest, FindProductByPrice) {
    ProductTree tree;
    ASSERT_TRUE(tree.insert(Product{"Keyboard", "Peripherals", 120000}));
    ASSERT_TRUE(tree.insert(Product{"Mouse", "Peripherals", 79000}));
    ASSERT_TRUE(tree.insert(Product{"Desk", "Furniture", 250000}));
    const auto found = tree.find(Product{79000}).lock();
    ASSERT_TRUE(found);
    EXPECT_EQ(found->name(), "Mouse");
    EXPECT_EQ(found->category(), "Peripherals");
    EXPECT_FALSE(tree.find(Product{250000}).expired());
    EXPECT_TRUE(tree.find(Product{100000}).expired());
}

TEST(ProductTreeTest, MoveLeaveSource) {
    ProductTree source;
    ASSERT_TRUE(source.insert(Product{"Mouse", "Peripherals", 79000}));
    const auto observed = source.find(Product{79000});
    ProductTree destination{std::move(source)};
    EXPECT_EQ(source.size(), 0u);
    EXPECT_TRUE(source.find(Product{79000}).expired());
    EXPECT_EQ(destination.size(), 1u);
    const auto original = observed.lock();
    ASSERT_TRUE(original);
    EXPECT_EQ(destination.find(Product{79000}).lock(), original);
}

TEST(ProductTreeTest, HeightCounts) {
    ProductTree tree;
    EXPECT_EQ(tree.height(), 0u);
    ASSERT_TRUE(tree.insert(Product{"Keyboard", "Peripherals", 120000}));
    EXPECT_EQ(tree.height(), 1u);
    ASSERT_TRUE(tree.insert(Product{"Mouse", "Peripherals", 79000}));
    ASSERT_TRUE(tree.insert(Product{"Desk", "Furniture", 250000}));
    EXPECT_EQ(tree.height(), 2u);
    ASSERT_TRUE(tree.insert(Product{"Chair", "Furniture", 180000}));
    EXPECT_EQ(tree.height(), 3u);
}

TEST(ProductTreeTest, EraseMissingKeys) {
    ProductTree tree;
    ASSERT_TRUE(tree.insert(Product{120000}));
    EXPECT_FALSE(tree.erase(Product{79000}));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_FALSE(tree.find(Product{120000}).expired());
}

TEST(ProductTreeTest, EraseLeaf) {
    ProductTree tree;
    ASSERT_TRUE(tree.insert(Product{120000}));
    ASSERT_TRUE(tree.insert(Product{79000}));
    const auto observed = tree.find(Product{79000});
    ASSERT_FALSE(observed.expired());
    ASSERT_TRUE(tree.erase(Product{79000}));
    EXPECT_TRUE(observed.expired());
    EXPECT_TRUE(tree.find(Product{79000}).expired());
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.height(), 1u);
    expect_prices(tree.in_order(), {120000});
}

TEST(ProductTreeTest, EraseRootWithOneChild) {
    ProductTree tree;
    ASSERT_TRUE(tree.insert(Product{120000}));
    ASSERT_TRUE(tree.insert(Product{79000}));
    ASSERT_TRUE(tree.erase(Product{120000}));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.height(), 1u);
    EXPECT_FALSE(tree.find(Product{79000}).expired());
    expect_prices(tree.in_order(), {79000});
}

TEST(ProductTreeTest, EraseWithTwoChildren) {
    ProductTree tree;
    for (Product::Price price : {120000, 79000, 250000, 150000, 180000}) {
        ASSERT_TRUE(tree.insert(Product{price}));
    }
    const auto removed = tree.find(Product{120000});
    const auto successor = tree.find(Product{150000});
    ASSERT_FALSE(removed.expired());
    ASSERT_TRUE(tree.erase(Product{120000}));
    EXPECT_EQ(tree.size(), 4u);
    EXPECT_TRUE(removed.expired());
    EXPECT_TRUE(tree.find(Product{120000}).expired());
    EXPECT_FALSE(tree.find(Product{180000}).expired());
    const auto original = successor.lock();
    ASSERT_TRUE(original);
    EXPECT_EQ(tree.find(Product{150000}).lock(), original);
    expect_prices(tree.in_order(), {79000, 150000, 180000, 250000});
}

TEST(ProductTreeTest, Traverses) {
    ProductTree tree;
    for (Product::Price price : {120000, 79000, 250000, 150000, 180000}) {
        ASSERT_TRUE(tree.insert(Product{price}));
    }
    expect_prices(tree.in_order(), {79000, 120000, 150000, 180000, 250000});
    expect_prices(tree.reverse_in_order(), {250000, 180000, 150000, 120000, 79000});
}

TEST(ProductTreeTest, TravercesEmptyTree) {
    ProductTree tree;
    EXPECT_TRUE(tree.in_order().empty());
    EXPECT_TRUE(tree.reverse_in_order().empty());
}

TEST(ProductTreeTest, ReleasesProductsOnEraseAndDestruction) {
    ASSERT_EQ(Product::live_count(), 0u);
    ProductSelection selection;
    {
        ProductTree tree;
        ASSERT_TRUE(tree.insert(Product{120000}));
        ASSERT_TRUE(tree.insert(Product{79000}));
        selection = tree.in_order();
        ASSERT_EQ(selection.size(), 2u);
        EXPECT_EQ(Product::live_count(), 2u);
        ASSERT_TRUE(tree.erase(Product{79000}));
        EXPECT_EQ(Product::live_count(), 1u);
        EXPECT_TRUE(selection.at(0).expired());
        EXPECT_FALSE(selection.at(1).expired());
    }
    EXPECT_EQ(Product::live_count(), 0u);
    EXPECT_EQ(selection.size(), 2u);
    EXPECT_TRUE(selection.at(1).expired());
}