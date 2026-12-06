#include <iostream>
#include <vector>
#include <deque>
#include <unordered_map>
#include <map>
#include <iterator>
#include <optional>
#include <list>
#include <algorithm>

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

class OrderBook {
    private:
        std::map<int, PriceLevel> bids;
        std::map<int, PriceLevel> asks;
        // maps id to (price level iterator, individual order iterator)
        std::unordered_map<int, OrderLocation> orderIndex; // MUST keep in sync with bids and asks 

    public:
        bool addOrder(Order order) {
            if (order.price <= 0 || order.quantity <= 0 || orderIndex.contains(order.id)) {
                return false;
            }
            // incoming buy order, check to see if it matches with resting sell order(s)
            if (order.isBuy) {
                while (order.quantity > 0 && !asks.empty() && asks.begin()->first <= order.price) {
                    PriceLevel& level = asks.begin()->second;
                    Order& bestAsk = level.orders.front();
                    int tradeQ = std::min(order.quantity, bestAsk.quantity);
                    level.totalQuantity -= tradeQ;

                    std::cout << "Trade: " << tradeQ << " shares at " << bestAsk.price << "\n";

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

                    std::cout << "Trade: " << tradeQ << " shares at " << bestBid.price << "\n";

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
            return true;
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
    std::cout << std::boolalpha;

    std::cout << book.addOrder({1, true, 10050, 200}) << "\n";
    std::cout << book.addOrder({2, true, -100, 200}) << "\n";
    std::cout << book.addOrder({3, true, 10050, -50}) << "\n";
    std::cout << book.addOrder({1, true, 10100, 300}) << "\n";
    std::cout << book.addOrder({4, true, 0, 100}) << "\n";
    std::cout << book.addOrder({5, true, 10050, 0}) << "\n";

    std::cout << book.getQuantityAtBestBid().value() << "\n";
}