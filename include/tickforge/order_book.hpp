#pragma once
#include <list>
#include <map>
#include <vector>
#include <functional>
#include "tickforge/types.hpp"

struct Order { OrderId id; Qty qty; };

class OrderBook {
public:
    std::vector<Trade> add_limit(OrderId id, Side side, Price price, Qty qty);
private:
    std::map<Price, std::list<Order>> asks_; 
    std::map<Price, std::list<Order>, std::greater<Price>> bids_;
};