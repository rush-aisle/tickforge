#pragma once
#include <vector>
#include "tickforge/types.hpp"

class OrderBook {
public:
    std::vector<Trade> add_limit(OrderId id, Side side, Price price, Qty qty);
private:
    bool has_sell_ = false; 
    OrderId sell_id_ = 0;    
    Price sell_price_ = 0;   
    Qty sell_qty_ = 0;        
};