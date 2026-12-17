#pragma once
#include <vector>
#include "tickforge/types.hpp"

class OrderBook {
public:
    std::vector<Trade> add_limit(OrderId id, Side side, Price price, Qty qty);
};