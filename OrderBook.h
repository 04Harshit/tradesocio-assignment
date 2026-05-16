#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Types.h"
#include <map>
#include <list>
#include <unordered_map>
#include <memory>
#include <vector>

class OrderBook {
private:
    std::map<double, std::list<std::shared_ptr<Order>>, std::greater<double>> bids;
    std::map<double, std::list<std::shared_ptr<Order>>, std::less<double>> asks;
    std::unordered_map<uint64_t, std::shared_ptr<Order>> orders;

public:
    OrderBook() = default;
    
    std::vector<Fill> executeNew(uint64_t id, Side side, double price, int qty);
    void executeCancel(uint64_t id);
    std::vector<Fill> executeModify(uint64_t id, double newPrice, int newQty);
    void print() const;
};

#endif // ORDERBOOK_H