#include <gtest/gtest.h>
#include "tickforge/order_book.hpp"

TEST(Book, BuyMeetsSellMakesOneTrade) {
    OrderBook book;
    book.add_limit(1, Side::Sell, 100, 10);
    auto trades = book.add_limit(2, Side::Buy, 100, 10);
    ASSERT_EQ(trades.size(), 1u);
    EXPECT_EQ(trades[0].price, 100);
    EXPECT_EQ(trades[0].qty, 10);
    EXPECT_EQ(trades[0].taker, 2u);
    EXPECT_EQ(trades[0].maker, 1u);
}

TEST(Book, PartialFillLeavesRemainder) {
    OrderBook book;
    book.add_limit(1, Side::Sell, 100, 10); 
    book.add_limit(2, Side::Buy, 100, 4);    
    auto trades = book.add_limit(3, Side::Buy, 100, 10);  
    ASSERT_EQ(trades.size(), 1u);
    EXPECT_EQ(trades[0].qty, 6);              
}

TEST(Book, FilledSellerIsRemoved) {
    OrderBook book;
    book.add_limit(1, Side::Sell, 100, 10);
    book.add_limit(2, Side::Buy, 100, 10);               
    auto trades = book.add_limit(3, Side::Buy, 100, 5);  
    EXPECT_EQ(trades.size(), 0u);
}

TEST(Book, BuyTakesCheapestSellerFirst) {
    OrderBook book;
    book.add_limit(1, Side::Sell, 101, 10); 
    book.add_limit(2, Side::Sell, 100, 10);
    auto trades = book.add_limit(3, Side::Buy, 101, 15);

    ASSERT_EQ(trades.size(), 2u);
    EXPECT_EQ(trades[0].maker, 2u);
    EXPECT_EQ(trades[0].qty, 10);
    EXPECT_EQ(trades[0].price, 100);
    EXPECT_EQ(trades[1].maker, 1u);
    EXPECT_EQ(trades[1].qty, 5);
    EXPECT_EQ(trades[1].price, 101);
}

TEST(Book, UnmatchedBuyerWaits) {
    OrderBook book;
    book.add_limit(1, Side::Buy, 99, 10);                 
    auto trades = book.add_limit(2, Side::Sell, 99, 10);  

    ASSERT_EQ(trades.size(), 1u);
    EXPECT_EQ(trades[0].maker, 1u);
    EXPECT_EQ(trades[0].taker, 2u);
    EXPECT_EQ(trades[0].price, 99);
}

TEST(Book, CancelledOrderDoesNotTrade) {
    OrderBook book;
    book.add_limit(1, Side::Sell, 100, 10);
    EXPECT_TRUE(book.cancel(1));              
    auto trades = book.add_limit(2, Side::Buy, 100, 10);
    EXPECT_EQ(trades.size(), 0u);
    EXPECT_FALSE(book.cancel(1));         
}

TEST(Book, CancelledBuyerDoesNotTrade) {
    OrderBook book;
    book.add_limit(1, Side::Buy, 100, 10);
    EXPECT_TRUE(book.cancel(1));
    auto trades = book.add_limit(2, Side::Sell, 100, 10);
    EXPECT_EQ(trades.size(), 0u);
    EXPECT_FALSE(book.cancel(1));
}