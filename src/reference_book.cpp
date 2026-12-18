#include "tickforge/reference_book.hpp"
#include <algorithm>

std::vector<Trade> ReferenceBook::add_limit(OrderId id, Side side, Price price, Qty qty) {
    std::vector<Trade> trades;

    while (qty > 0) {
        int best = -1;
        for (int i = 0; i < static_cast<int>(orders_.size()); ++i) {
            const Resting& o = orders_[i];
            if (o.side == side) { continue; }                   
            if (side == Side::Buy  && o.price > price) { continue; }  
            if (side == Side::Sell && o.price < price) { continue; }

            if (best == -1) { 
                best = i; 
                continue; 
            }

            const Resting& b = orders_[best];
            bool better;
            if (o.price != b.price) {
                better = (side == Side::Buy) ? (o.price < b.price) : (o.price > b.price);  
            } else {
                better = o.seq < b.seq;                      
            }
            if (better) { best = i; }
        }
        if (best == -1) { break; }                              

        Resting& maker = orders_[best];
        Qty traded = std::min(qty, maker.qty);
        trades.push_back({id, maker.id, maker.price, traded}); 
        qty -= traded;
        maker.qty -= traded;
        if (maker.qty == 0) { orders_.erase(orders_.begin() + best); }
    }

    if (qty > 0) { orders_.push_back({id, side, price, qty, next_seq_++}); }
    return trades;
}

bool ReferenceBook::cancel(OrderId id) {
    for (size_t i = 0; i < orders_.size(); ++i) {
        if (orders_[i].id == id) {
            orders_.erase(orders_.begin() + i);
            return true;
        }
    }
    return false;
}