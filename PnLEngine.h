#ifndef PNLENGINE_H
#define PNLENGINE_H

#include "Types.h"

class PnLEngine {
private:
    int netQty = 0;
    double avgPrice = 0.0;
    double realizedPnL = 0.0;
    double lastPrice = 0.0;

public:
    PnLEngine() = default;

    void executeFill(int qty, double price, Side side);
    void executePrice(double price);
    void print() const;
};

#endif // PNLENGINE_H