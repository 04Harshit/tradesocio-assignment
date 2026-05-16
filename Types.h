#ifndef TYPES_H
#define TYPES_H

#include <cstdint>

enum class Side { BUY, SELL };

struct Order {
    uint64_t id;
    Side side;
    double price;
    int qty;
};

struct Fill {
    uint64_t orderId1; // Aggressive order (incoming)
    uint64_t orderId2; // Passive order (resting)
    int qty;
    double price;
};

#endif // TYPES_H