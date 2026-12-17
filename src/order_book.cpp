#include "tickforge/order_book.hpp"
#include <algorithm>

std::vector<Trade> OrderBook::add_limit(OrderId id, Side side, Price price, Qty qty) {
    std::vector<Trade> trades;

    if (side == Side::Sell) {
        asks_[price].push_back({id, qty});
        return trades;
    }

    while (qty > 0 && !asks_.empty()) {
        auto best = asks_.begin();
        if (best->first > price) break;

        Order& seller = best->second.front();
        Qty traded = std::min(qty, seller.qty);
        trades.push_back({id, seller.id, best->first, traded});

        qty -= traded;
        seller.qty -= traded;

        if (seller.qty == 0) best->second.pop_front();
        if (best->second.empty()) asks_.erase(best);
    }
    return trades;
}