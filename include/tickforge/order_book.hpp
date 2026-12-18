#pragma once
#include <functional>
#include <iterator>
#include <list>
#include <map>
#include <unordered_map>
#include <vector>
#include "tickforge/types.hpp"

struct Location {
    Side side;
    Price price;
    std::list<Order>::iterator it;
};

class OrderBook {
public:
    std::vector<Trade> add_limit(OrderId id, Side side, Price price, Qty qty);
    bool cancel(OrderId id);
private:
    std::map<Price, std::list<Order>> asks_; 
    std::map<Price, std::list<Order>, std::greater<Price>> bids_; 
    std::unordered_map<OrderId, Location> index_;
};