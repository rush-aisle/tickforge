#pragma once
#include <cstdint>
using OrderId = uint64_t;
using Price = int64_t;
using Qty = int64_t;
enum class Side { Buy, Sell };
struct Order { OrderId id; Qty qty; };
struct Trade { OrderId taker, maker; Price price; Qty qty; };
