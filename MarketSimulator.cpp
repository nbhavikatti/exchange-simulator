#include "MarketSimulator.hpp"
#include <algorithm>

MarketSimulator::MarketSimulator(OrderBook& book) : book(book), rng(std::random_device{}()) {}

void MarketSimulator::tick() {
    std::uniform_int_distribution<int> drift(-5, 5);
    referencePrice += drift(rng);
    referencePrice = std::max(referencePrice, 51);

    std::uniform_int_distribution<int> random_behavior(1, 100);
    int val = random_behavior(rng);

    if ((val <= 20) && (!simulatedOrderIds.empty())) {
        std::uniform_int_distribution<int> rand_index(0, simulatedOrderIds.size() - 1);
        int ind = rand_index(rng);

        book.cancelOrder(simulatedOrderIds[ind]);
        simulatedOrderIds[ind] = simulatedOrderIds.back();
        simulatedOrderIds.pop_back();

        return;
    }

    std::uniform_int_distribution<int> qty(10, 500);
    std::uniform_int_distribution<int> binary_buy(0, 1);
    std::uniform_int_distribution<int> price_delta(-50, 50);

    int quantity = qty(rng);
    int buy = binary_buy(rng);
    bool isBuy = (buy == 1);
    int price_offset = price_delta(rng);

    std::optional<int> result = book.addOrder(isBuy, referencePrice + price_offset, quantity);

    if (result.has_value()) {
        simulatedOrderIds.push_back(result.value());
    }
}