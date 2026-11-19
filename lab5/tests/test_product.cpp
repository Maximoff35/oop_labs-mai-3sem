#include "product.hpp"

#include <gtest/gtest.h>
#include <stdexcept>
#include <utility>

TEST(ProductTest, StoresAllField) {
    const Product product{"Mouse", "Peripherals", 79000};
    EXPECT_EQ(product.name(), "Mouse");
    EXPECT_EQ(product.category(), "Peripherals");
    EXPECT_EQ(product.price(), 79000);
}

TEST(ProductTest, ConstructorPriceOnly) {
    const Product key{79000};
    const Product product{"Mouse", "Peripherals", 79000};
    EXPECT_TRUE(key.name().empty());
    EXPECT_TRUE(key.category().empty());
    EXPECT_EQ(key.price(), 79000);
    EXPECT_TRUE(key == product);
}

TEST(ProductTest, CompareOnlyByPrice) {
    const Product mouse{"Mouse", "Peripherals", 79000};
    const Product lamp{"Lamp", "Lighting", 79000};
    const Product keyboard{"Keyboard", "Peripherals", 120000};
    EXPECT_TRUE(mouse == lamp);
    EXPECT_FALSE(mouse < lamp);
    EXPECT_FALSE(lamp < mouse);
    EXPECT_TRUE(mouse < keyboard);
    EXPECT_FALSE(mouse == keyboard);
    EXPECT_FALSE(keyboard < mouse);
}

TEST(ProductTest, NegativePrices) {
    const auto before = Product::live_count();
    EXPECT_THROW(Product("Mouse", "Peripherals", -1), std::invalid_argument);
    EXPECT_THROW(Product(-1), std::invalid_argument);
    EXPECT_EQ(Product::live_count(), before);
}

TEST(ProductTest, CountsLiveObjects) {
    ASSERT_EQ(Product::live_count(), 0u);
    {
        Product original{"Mouse", "Peripherals", 79000};
        EXPECT_EQ(Product::live_count(), 1u);
        Product copy{original};
        EXPECT_EQ(Product::live_count(), 2u);
        EXPECT_EQ(copy.name(), "Mouse");
        Product moved{std::move(copy)};
        EXPECT_EQ(Product::live_count(), 3u);
        EXPECT_EQ(moved.name(), "Mouse");
        EXPECT_EQ(moved.price(), 79000);
        copy = original;
        EXPECT_EQ(Product::live_count(), 3u);
        moved = std::move(copy);
        EXPECT_EQ(Product::live_count(), 3u);
    }
    EXPECT_EQ(Product::live_count(), 0u);
}