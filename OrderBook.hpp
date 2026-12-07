#pragma once // only include this file once per translation unit (cpp file)

#include <map> // Sorted bids and asks
#include <list> // FIFO orders at each price level
#include <unordered_map> // Order ID lookup
#include <optional> // Values that may not exist
#include <vector> // Trade history and snapshots
#include <utility> // std::pair

struct Order {
    int id;
    bool isBuy;
    int price;
    int quantity;
};

struct PriceLevel {
    int totalQuantity = 0;
    std::list<Order> orders;
};

struct OrderLocation {
    std::map<int, PriceLevel>::iterator priceIterator;
    std::list<Order>::iterator orderIterator;
};

struct Trade {
    int id;
    int buyOrderId;
    int sellOrderId;
    int price;
    int quantity;
};

class OrderBook {
private:
    std::map<int, PriceLevel> bids;
    std::map<int, PriceLevel> asks;
    // maps id to (price level iterator, individual order iterator)
    std::unordered_map<int, OrderLocation> orderIndex; // MUST keep in sync with bids and asks
    std::vector<Trade> trades;

    int nextOrderId = 1;
    int nextTradeId = 1;

public:
    std::optional<int> addOrder(bool isBuy, int price, int quantity);
    bool cancelOrder(int orderId);

    std::optional<int> getBestBid() const;
    std::optional<int> getBestAsk() const;
    std::optional<int> getSpread() const;
    std::optional<int> getQuantityAtBestBid() const;

    const std::vector<Trade>& getTrades() const;

    std::vector<std::pair<int, int>> getBids() const;
    std::vector<std::pair<int, int>> getAsks() const;
    std::vector<Order> getActiveOrders() const;
};
