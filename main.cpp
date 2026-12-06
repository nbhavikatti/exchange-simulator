#include <iostream>
#include <vector>
#include <deque>
#include <unordered_map>
#include <map>
#include <iterator>
#include <optional>
#include <list>
#include <algorithm>
#include <ranges>

struct Order {
    int id;
    bool isBuy;
    int price;
    int quantity;
};

struct Trade {
    int id;
    int buyOrderId;
    int sellOrderId;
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
        std::optional<int> addOrder(bool isBuy, int price, int quantity) {
            if (price <= 0 || quantity <= 0) {
                return std::nullopt;
            }
            Order order = {nextOrderId, isBuy, price, quantity};
            nextOrderId++;
            // incoming buy order, check to see if it matches with resting sell order(s)
            if (order.isBuy) {
                while (order.quantity > 0 && !asks.empty() && asks.begin()->first <= order.price) {
                    PriceLevel& level = asks.begin()->second;
                    Order& bestAsk = level.orders.front();
                    int tradeQ = std::min(order.quantity, bestAsk.quantity);
                    level.totalQuantity -= tradeQ;

                    Trade trade = {nextTradeId, order.id, bestAsk.id, bestAsk.price, tradeQ};
                    trades.push_back(trade);
                    nextTradeId++;

                    bestAsk.quantity -= tradeQ;
                    order.quantity -= tradeQ;

                    if (bestAsk.quantity == 0) {
                        orderIndex.erase(bestAsk.id);
                        level.orders.pop_front();
                        if (level.orders.empty()) {
                            asks.erase(asks.begin());
                        }
                    }
                }
                if (order.quantity > 0) {
                    auto it = bids.try_emplace(order.price).first;

                    PriceLevel& level = it->second;

                    level.orders.push_back(order);
                    level.totalQuantity += order.quantity;

                    OrderLocation oL;
                    oL.priceIterator = it;
                    oL.orderIterator = std::prev(level.orders.end());

                    orderIndex[order.id] = oL;
                }
            } 
            // incoming sell order, check to see if it matches with resting buy order(s)
            else {
                while (order.quantity > 0 && !bids.empty() && bids.rbegin()->first >= order.price) {
                    PriceLevel& level = bids.rbegin()->second;
                    Order& bestBid = level.orders.front();
                    int tradeQ = std::min(order.quantity, bestBid.quantity);
                    level.totalQuantity -= tradeQ;

                    Trade trade = {nextTradeId, bestBid.id, order.id, bestBid.price, tradeQ};
                    trades.push_back(trade);
                    nextTradeId++;

                    bestBid.quantity -= tradeQ;
                    order.quantity -= tradeQ;

                    if (bestBid.quantity == 0) {
                        orderIndex.erase(bestBid.id);
                        level.orders.pop_front();
                        if (level.orders.empty()) {
                            bids.erase(std::prev(bids.end()));
                        }
                    }
                }
                if (order.quantity > 0) {
                    auto it = asks.try_emplace(order.price).first;

                    PriceLevel& level = it->second;

                    level.orders.push_back(order);
                    level.totalQuantity += order.quantity;

                    OrderLocation oL;
                    oL.priceIterator = it;
                    oL.orderIterator = std::prev(level.orders.end());

                    orderIndex[order.id] = oL;
                }
            }
            return order.id;
        }

        std::vector<std::pair<int, int>> getBids() const {
            std::vector<std::pair<int, int>> result;
            result.reserve(bids.size());

            // Traverse bids in descending order (reverse range-based for loop)
            for (const auto& entry : bids | std::views::reverse) {
                int price = entry.first;
                int quantity = entry.second.totalQuantity;
                result.push_back({price, quantity});
            }

            return result;
        }

        std::vector<std::pair<int, int>> getAsks() const {
            std::vector<std::pair<int, int>> result;
            result.reserve(asks.size());

            // Traverse asks in ascending order
            for (const auto& entry : asks) {
                int price = entry.first;
                int quantity = entry.second.totalQuantity;
                result.push_back({price, quantity});
            }

            return result;
        }

        // first const: caller cannot modify the vector through the returned reference
        // second const: method cannot modify the OrderBook object's ordinary member variables
        const std::vector<Trade>& getTrades() const {
            return trades;
        }

        std::optional<int> getBestBid() const {
            if (bids.empty()) {
                return std::nullopt;
            }
            return bids.rbegin()->first;
        }

        std::optional<int> getBestAsk() const {
            if (asks.empty()) {
                return std::nullopt;
            }
            return asks.begin()->first;
        }

        std::optional<int> getSpread() const {
            if (bids.empty() || asks.empty()) {
                return std::nullopt;
            }
            return getBestAsk().value() - getBestBid().value();
        }

        std::optional<int> getQuantityAtBestBid() const {
            if (bids.empty()) {
                return std::nullopt;
            }
            return bids.rbegin()->second.totalQuantity;
        }

        bool cancelOrder(int orderId) {
            auto it = orderIndex.find(orderId); // auto tells C++ to infer the variable's type (hashmap iterator)
            if (it == orderIndex.end()) { // orderId doesn't exist
                return false;
            }
            OrderLocation oL = it->second;
            PriceLevel& level = oL.priceIterator->second;
            const Order& order = *oL.orderIterator;

            level.totalQuantity -= order.quantity;
    
            bool isBuy = order.isBuy;
            orderIndex.erase(it);
            level.orders.erase(oL.orderIterator);
            if (level.orders.empty()) {
                if (isBuy) {
                    bids.erase(oL.priceIterator);
                }
                else {
                    asks.erase(oL.priceIterator);
                }
            }
            
            return true;
        }
};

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