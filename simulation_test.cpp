#include "OrderBook.hpp"
#include "MarketSimulator.hpp"
#include <iostream>

int main() {
    OrderBook book;
    MarketSimulator simulator(book);

    // generate 100 random orders
    for (int i = 0; i < 100; i++) {
        simulator.tick();
    }

    std::cout << "Bids:\n";
    for (const auto& [price, quantity] : book.getBids()) {
        std::cout << price / 100.0 << " | " << quantity << "\n";
    }

    std::cout << "\nAsks:\n";
    for (const auto& [price, quantity] : book.getAsks()) {
        std::cout << price / 100.0 << " | " << quantity << "\n";
    }

    std::cout << "\nTotal trades: " << book.getTrades().size() << "\n";
    std::cout << "Active orders: " << book.getActiveOrders().size() << "\n";

    return 0;
}