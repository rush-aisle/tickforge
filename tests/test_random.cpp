#include <gtest/gtest.h>
#include <cstdlib>
#include "tickforge/order_book.hpp"
#include "tickforge/reference_book.hpp"

static bool same(const Trade& a, const Trade& b) {
    return a.taker == b.taker && a.maker == b.maker &&
           a.price == b.price && a.qty == b.qty;
}

TEST(Random, RealBookMatchesReference) {
    for (unsigned seed = 1; seed <= 50; ++seed) {
        srand(seed);                       
        OrderBook real;
        ReferenceBook ref;
        OrderId next_id = 1;

        for (int step = 0; step < 2000; ++step) {
            if (rand() % 5 == 0 && next_id > 1) {
                OrderId id = 1 + rand() % (next_id - 1);
                ASSERT_EQ(real.cancel(id), ref.cancel(id)) << "cancel differs: seed " << seed << " step " << step;
            } else {
                Side side = (rand() % 2) ? Side::Buy : Side::Sell;
                Price price = 95 + rand() % 11;     
                Qty qty = 1 + rand() % 10;         
                auto a = real.add_limit(next_id, side, price, qty);
                auto b = ref.add_limit(next_id, side, price, qty);
                ++next_id;

                ASSERT_EQ(a.size(), b.size()) << "trade count differs: seed " << seed << " step " << step;
                for (size_t i = 0; i < a.size(); ++i) {
                    ASSERT_TRUE(same(a[i], b[i])) << "trade " << i << " differs: seed " << seed << " step " << step;
                }
            }
        }
    }
}