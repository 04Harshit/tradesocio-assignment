#include "PnLEngine.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <cstdio>

void PnLEngine::executeFill(int qty, double price, Side side) {
    int fillQty = (side == Side::BUY) ? qty : -qty;
    
    if (netQty == 0) {
        netQty = fillQty;
        avgPrice = price;
    } 
    else if ((netQty > 0 && fillQty > 0) || (netQty < 0 && fillQty < 0)) {
        double totalCost = (static_cast<double>(netQty) * avgPrice) + (static_cast<double>(fillQty) * price);
        netQty += fillQty;
        avgPrice = totalCost / static_cast<double>(netQty);
    } 
    else {
        int closedQty = std::min(std::abs(netQty), std::abs(fillQty));
        double tradePnL = 0.0;
        
        if (netQty > 0) {
            tradePnL = static_cast<double>(closedQty) * (price - avgPrice);
        } else {
            tradePnL = static_cast<double>(closedQty) * (avgPrice - price);
        }
        
        realizedPnL += tradePnL;
        netQty += fillQty;
        
        if (netQty == 0) {
            avgPrice = 0.0;
        } else if (std::abs(fillQty) > closedQty) {
            avgPrice = price;
        }
    }
}

void PnLEngine::executePrice(double price) { 
    lastPrice = price; 
}

void PnLEngine::print() const {
    double unrealized = static_cast<double>(netQty) * (lastPrice - avgPrice);
    std::printf("\n================= POSITION & PNL ===============\n");
    std::printf(" Net Position  : %d\n", netQty);
    std::printf(" Avg Cost Price: %.2f\n", avgPrice);
    std::printf(" Realized PnL  : %.2f\n", realizedPnL);
    std::printf(" Unrealized PnL: %.2f (at Last Price: %.2f)\n", unrealized, lastPrice);
    std::printf("================================================\n");
}