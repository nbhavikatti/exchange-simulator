#include "OrderBook.hpp"
#include <iostream> // standard input and output streams from the console

int main() {
    OrderBook book;

    book.addOrder(true, 10000, 200);
    book.addOrder(true, 10050, 100);
    book.addOrder(true, 10000, 150);
    book.addOrder(true, 9950, 300);

    book.addOrder(false, 10200, 400);
    book.addOrder(false, 10100, 200);
    book.addOrder(false, 10100, 50);

    std::cout << "BIDS:\n";
    for (const auto& entry : book.getBids()) {
        std::cout << entry.first << " | " << entry.second << "\n";
    }

    std::cout << "ASKS:\n";
    for (const auto& entry : book.getAsks()) {
        std::cout << entry.first << " | " << entry.second << "\n";
    }
}