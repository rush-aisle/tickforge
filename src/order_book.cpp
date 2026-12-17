#include "tickforge/order_book.hpp"

std::vector<Trade> OrderBook::add_limit(OrderId id, Side side, Price price, Qty qty) {
    if (side == Side::Sell) {
        has_sell_ = true;
        sell_id_ = id;
        sell_price_ = price;
        sell_qty_ = qty;
        return {};
    }

    if (has_sell_ && price >= sell_price_) {
        Qty traded = std::min(qty, sell_qty_);
        sell_qty_ -= traded;
        if(sell_qty_ == 0) { has_sell_ = false; }
        return { Trade{id, sell_id_, sell_price_, traded} };
    }
    return {};
}