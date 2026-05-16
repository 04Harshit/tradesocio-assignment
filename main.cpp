#include "OrderBook.h"
#include "PnLEngine.h"
#include <iostream>

int main() {
    OrderBook book;
    PnLEngine pnl;

    std::cout << "--- Initializing Market Simulation ---\n";

    std::cout << "\n[Command: NEW] Placing resting Sell limit order (ID: 100, 10 units @ $100)\n";
    book.executeNew(100, Side::SELL, 100.0, 10);
    
    std::cout << "[Command: NEW] Placing resting Buy limit order (ID: 101, 5 units @ $90)\n";
    book.executeNew(101, Side::BUY, 90.0, 5);
    
    book.print();

    std::cout << "\n[Command: NEW] Incoming Aggressive Buy Order crosses the spread (ID: 102, 4 units @ $100)\n";
    auto fills = book.executeNew(102, Side::BUY, 100.0, 4);

    for (const auto& f : fills) {
        std::cout << " >> MATCH EVENT: Aggressive ID " << f.orderId1 << " hit Passive ID " << f.orderId2 << " (" << f.qty << " units @ $" << f.price << ")\n";
        
        std::cout << "[Command: FILL] Updating Position Tracker for trade transaction\n";
        pnl.executeFill(f.qty, f.price, Side::BUY); 
    }

    std::cout << "\n[Command: PRICE] Market shifts up. Setting current ticker index to $105\n";
    pnl.executePrice(105.0);

    pnl.print();

    std::cout << "\n[Command: MODIFY] Changing resting Buy order 101 from 5 units to an increased 15 units @ $92\n";
    std::cout << "                 (Expectation: This should lose time priority and move to the back)\n";
    book.executeModify(101, 92.0, 15);
    book.print();

    std::cout << "\n[Command: CANCEL] Removing order 100 from the book entirely\n";
    book.executeCancel(100);
    book.print();

    std::cout << "\nAll requirements executed natively through direct engine commands.\n";
    return 0;
}