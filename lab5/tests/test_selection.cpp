#include "product_selection.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <utility>

TEST(ProductSelectionTest, Grows) {
    ProductSelection selection;
    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.capacity(), 0u);
    const auto first = std::make_shared<const Product>(35000);
    const auto second = std::make_shared<const Product>(79000);
    const auto third = std::make_shared<const Product>(120000);
    selection.push_back(first);
    EXPECT_EQ(selection.capacity(), 1u);
    selection.push_back(second);
    EXPECT_EQ(selection.capacity(), 2u);
    selection.push_back(third);
    EXPECT_EQ(selection.size(), 3u);
    EXPECT_EQ(selection.capacity(), 4u);
    EXPECT_EQ(selection.at(0).lock(), first);
    EXPECT_EQ(selection.at(1).lock(), second);
    EXPECT_EQ(selection.at(2).lock(), third);
    EXPECT_THROW(selection.at(3), std::out_of_range);
}

TEST(ProductSelectionTest, CopiesArray) {
    auto owner = std::make_shared<const Product>(79000);
    ProductSelection original;
    original.push_back(owner);
    const ProductSelection copied{original};
    ProductSelection assigned;
    assigned = original;
    original = ProductSelection{};
    EXPECT_TRUE(original.empty());
    ASSERT_EQ(copied.size(), 1u);
    ASSERT_EQ(assigned.size(), 1u);
    EXPECT_EQ(copied.at(0).lock(), owner);
    EXPECT_EQ(assigned.at(0).lock(), owner);
    owner.reset();
    EXPECT_TRUE(copied.at(0).expired());
    EXPECT_TRUE(assigned.at(0).expired());
}

TEST(ProductSelectionTest, MoveSource) {
    const auto owner = std::make_shared<const Product>(79000);
    ProductSelection source;
    source.push_back(owner);
    ProductSelection moved{std::move(source)};
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.capacity(), 0u);
    ProductSelection destination;
    destination = std::move(moved);
    EXPECT_EQ(moved.capacity(), 0u);
    ASSERT_EQ(destination.size(), 1u);
    EXPECT_EQ(destination.capacity(), 1u);
    EXPECT_EQ(destination.at(0).lock(), owner);
}