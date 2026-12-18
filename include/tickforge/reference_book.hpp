#pragma once
#include <vector>
#include "tickforge/types.hpp"

class ReferenceBook {
public:
    std::vector<Trade> add_limit(OrderId id, Side side, Price price, Qty qty);
    bool cancel(OrderId id);
private:
    struct Resting {
        OrderId id;
        Side side;
        Price price;
        Qty qty;
        uint64_t seq;
    };
    std::vector<Resting> orders_;
    uint64_t next_seq_ = 0;
};