#include <gtest/gtest.h>
#include "tickforge/reference_book.hpp"

TEST(Reference, BuyTakesCheapestSellerFirst) {
    ReferenceBook book;
    book.add_limit(1, Side::Sell, 101, 10);
    book.add_limit(2, Side::Sell, 100, 10);
    auto trades = book.add_limit(3, Side::Buy, 101, 15);

    ASSERT_EQ(trades.size(), 2u);
    EXPECT_EQ(trades[0].maker, 2u);
    EXPECT_EQ(trades[0].qty, 10);
    EXPECT_EQ(trades[1].maker, 1u);
    EXPECT_EQ(trades[1].qty, 5);
}

TEST(Reference, CancelRemovesOrder) {
    ReferenceBook book;
    book.add_limit(1, Side::Buy, 100, 10);
    EXPECT_TRUE(book.cancel(1));
    EXPECT_EQ(book.add_limit(2, Side::Sell, 100, 10).size(), 0u);
    EXPECT_FALSE(book.cancel(1));
}