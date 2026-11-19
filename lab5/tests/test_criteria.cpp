#include "product_criterion.hpp"
#include "product_tree.hpp"

#include <gtest/gtest.h>
#include <cstddef>

TEST(ProductCriterionTest, PriceBelowTest) {
    ProductTree tree;
    ASSERT_TRUE(tree.insert(Product{100000}));
    ASSERT_TRUE(tree.insert(Product{79000}));
    ASSERT_TRUE(tree.insert(Product{35000}));
    ASSERT_TRUE(tree.insert(Product{250000}));
    const auto result = tree.select(PriceBelow{100000});
    ASSERT_EQ(result.size(), 2u);
    const auto first = result.at(0).lock();
    const auto second = result.at(1).lock();
    ASSERT_TRUE(first);
    ASSERT_TRUE(second);
    EXPECT_EQ(first->price(), 35000);
    EXPECT_EQ(second->price(), 79000);
}

TEST(ProductCriterionTest, ReturnsEmpty) {
    ProductTree tree;
    const PriceBelow criterion{79000};
    EXPECT_TRUE(tree.select(criterion).empty());
    ASSERT_TRUE(tree.insert(Product{79000}));
    EXPECT_TRUE(tree.select(criterion).empty());
}

TEST(ProductCriterionTest, NotChangeTree) {
    ProductTree tree;
    ASSERT_TRUE(tree.insert(Product{120000}));
    ASSERT_TRUE(tree.insert(Product{79000}));
    ASSERT_TRUE(tree.insert(Product{250000}));
    const auto before = tree.in_order();
    const auto height_before = tree.height();
    const auto filtered = tree.select(PriceBelow{100000});
    const auto all = tree.select(AllProducts{});
    const auto after = tree.in_order();
    EXPECT_EQ(filtered.size(), 1u);
    EXPECT_EQ(tree.size(), before.size());
    EXPECT_EQ(tree.height(), height_before);
    ASSERT_EQ(all.size(), before.size());
    ASSERT_EQ(after.size(), before.size());
    for (std::size_t i = 0; i < before.size(); ++i) {
        const auto product = before.at(i).lock();
        ASSERT_TRUE(product);
        EXPECT_EQ(all.at(i).lock(), product);
        EXPECT_EQ(after.at(i).lock(), product);
    }
}

TEST(ProductCriterionTest, ErasedItem) {
    ProductTree tree;
    ASSERT_TRUE(tree.insert(Product{79000}));
    ASSERT_TRUE(tree.insert(Product{35000}));
    const auto result = tree.select(PriceBelow{100000});
    const ProductSelection copied{result};
    ASSERT_EQ(result.size(), 2u);
    ASSERT_EQ(copied.size(), 2u);
    ASSERT_TRUE(tree.erase(Product{79000}));
    EXPECT_EQ(result.size(), 2u);
    EXPECT_EQ(copied.size(), 2u);
    EXPECT_FALSE(result.at(0).expired());
    EXPECT_FALSE(copied.at(0).expired());
    EXPECT_TRUE(result.at(1).expired());
    EXPECT_TRUE(copied.at(1).expired());
}