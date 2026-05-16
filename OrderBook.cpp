#include "OrderBook.h"
#include <iostream>
#include <algorithm>

std::vector<Fill> OrderBook::executeNew(uint64_t id, Side side, double price, int qty) {
    std::vector<Fill> fills;
    if (qty <= 0) return fills;

    auto newOrder = std::make_shared<Order>(Order{id, side, price, qty});

    if (side == Side::BUY) {
        auto it = asks.begin();
        while (it != asks.end() && newOrder->qty > 0) {
            double askPrice = it->first;
            if (newOrder->price >= askPrice) {
                auto& queue = it->second;
                while (!queue.empty() && newOrder->qty > 0) {
                    auto resting = queue.front();
                    int matchedQty = std::min(newOrder->qty, resting->qty);

                    fills.push_back({newOrder->id, resting->id, matchedQty, askPrice});

                    newOrder->qty -= matchedQty;
                    resting->qty -= matchedQty;

                    if (resting->qty == 0) {
                        orders.erase(resting->id);
                        queue.pop_front();
                    }
                }
                if (queue.empty()) it = asks.erase(it);
                else ++it;
            } else {
                break;
            }
        }
    } else {
        auto it = bids.begin();
        while (it != bids.end() && newOrder->qty > 0) {
            double bidPrice = it->first;
            if (newOrder->price <= bidPrice) {
                auto& queue = it->second;
                while (!queue.empty() && newOrder->qty > 0) {
                    auto resting = queue.front();
                    int matchedQty = std::min(newOrder->qty, resting->qty);

                    fills.push_back({newOrder->id, resting->id, matchedQty, bidPrice});

                    newOrder->qty -= matchedQty;
                    resting->qty -= matchedQty;

                    if (resting->qty == 0) {
                        orders.erase(resting->id);
                        queue.pop_front();
                    }
                }
                if (queue.empty()) it = bids.erase(it);
                else ++it;
            } else {
                break;
            }
        }
    }

    if (newOrder->qty > 0) {
        orders[id] = newOrder;
        if (side == Side::BUY) {
            bids[price].push_back(newOrder);
        } else {
            asks[price].push_back(newOrder);
        }
    }
    return fills;
}

void OrderBook::executeCancel(uint64_t id) {
    auto lookup = orders.find(id);
    if (lookup == orders.end()) return;
    
    auto order = lookup->second;
    if (order->side == Side::BUY) {
        bids[order->price].remove(order);
        if (bids[order->price].empty()) bids.erase(order->price);
    } else {
        asks[order->price].remove(order);
        if (asks[order->price].empty()) asks.erase(order->price);
    }
    orders.erase(lookup);
}

std::vector<Fill> OrderBook::executeModify(uint64_t id, double newPrice, int newQty) {
    auto lookup = orders.find(id);
    if (lookup == orders.end()) return {};

    auto order = lookup->second;

    // Rule: Lose priority if price changes OR quantity increases
    if (newPrice != order->price || newQty > order->qty) {
        Side savedSide = order->side;
        executeCancel(id); 
        return executeNew(id, savedSide, newPrice, newQty); 
    } 
    else {
        // Keep priority if quantity drops or stays the same
        order->qty = newQty;
        return {};
    }
}

void OrderBook::print() const {
    std::cout << "\n================= ORDER BOOK =================\n";
    std::cout << "--- ASKS (Sells) ---\n";
    for (auto const& [price, list] : asks) {
        int total = 0;
        for (auto const& ord : list) total += ord->qty;
        std::cout << "  Price: " << price << " | Total Vol: " << total << "\n";
    }
    std::cout << "--- BIDS (Buys) ---\n";
    for (auto const& [price, list] : bids) {
        int total = 0;
        for (auto const& ord : list) total += ord->qty;
        std::cout << "  Price: " << price << " | Total Vol: " << total << "\n";
    }
    std::cout << "==============================================\n";
}