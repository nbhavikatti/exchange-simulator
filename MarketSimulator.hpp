#pragma once

#include "OrderBook.hpp"
#include <random>

class MarketSimulator {
  private:
    OrderBook& book;
    std::mt19937 rng;
    std::vector<int> simulatedOrderIds;

    int referencePrice = 10000;

  public:
    explicit MarketSimulator(OrderBook& book);

    void tick();
};