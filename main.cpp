#include <iostream>
#include <vector>
#include <deque>
#include <unordered_map>
#include <map>
#include <iterator>
#include <optional>
#include <list>

struct Order {
    int id;
    bool isBuy;
    int price;
    int quantity;
};

struct OrderLocation {
    std::map<int, std::list<Order>>::iterator priceIterator;
    std::list<Order>::iterator orderIterator;
};

class OrderBook {
    private:
        std::map<int, std::list<Order>> bids;
        std::map<int, std::list<Order>> asks;
        // maps id to (price level iterator, individual order iterator)
        std::unordered_map<int, OrderLocation> orderIndex; // MUST keep in sync with bids and asks 

    public:
        void addOrder(Order order) {
            if (order.isBuy) {
                while (order.quantity > 0 && !asks.empty() && asks.begin()->first <= order.price) {
                    Order& bestAsk = asks.begin()->second.front();
                    int tradeQ = std::min(order.quantity, bestAsk.quantity);
                    std::cout << "Trade: " << tradeQ << " shares at " << bestAsk.price << "\n";
                    bestAsk.quantity -= tradeQ;
                    order.quantity -= tradeQ;
                    if (bestAsk.quantity == 0) {
                        orderIndex.erase(bestAsk.id);
                        asks.begin()->second.pop_front();
                        if (asks.begin()->second.empty()) {
                            asks.erase(asks.begin());
                        }
                    }
                }
                if (order.quantity > 0) {
                    bids[order.price].push_back(order);
                    OrderLocation oL;
                    oL.priceIterator = bids.find(order.price);
                    oL.orderIterator = std::prev(oL.priceIterator->second.end());
                    orderIndex[order.id] = oL;
                }
            } 
            
            else {
                while (order.quantity > 0 && !bids.empty() && bids.rbegin()->first >= order.price) {
                    Order& bestBid = bids.rbegin()->second.front();
                    int tradeQ = std::min(order.quantity, bestBid.quantity);
                    std::cout << "Trade: " << tradeQ << " shares at " << bestBid.price << "\n";
                    bestBid.quantity -= tradeQ;
                    order.quantity -= tradeQ;
                    if (bestBid.quantity == 0) {
                        orderIndex.erase(bestBid.id);
                        bids.rbegin()->second.pop_front();
                        if (bids.rbegin()->second.empty()) {
                            bids.erase(std::prev(bids.end()));
                        }
                    }
                }
                if (order.quantity > 0) {
                    asks[order.price].push_back(order);
                    OrderLocation oL;
                    oL.priceIterator = asks.find(order.price);
                    oL.orderIterator = std::prev(oL.priceIterator->second.end());
                    orderIndex[order.id] = oL;
                }
            }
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
            int qAtBB = 0;
            for (const Order& o : bids.rbegin()->second) {
                qAtBB += o.quantity;
            }
            return qAtBB;
        }

        bool cancelOrder(int orderId) {
            auto it = orderIndex.find(orderId); // auto tells C++ to infer the variable's type ()
            if (it == orderIndex.end()) { // orderId doesn't exist
                return false;
            }
            OrderLocation oL = it->second;
            bool isBuy = oL.orderIterator->isBuy;
            orderIndex.erase(it);
            oL.priceIterator->second.erase(oL.orderIterator);
            if (oL.priceIterator->second.empty()) {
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

    book.addOrder({1, true, 10050, 200});
    book.addOrder({2, false, 10125, 150});

    std::cout << std::boolalpha;

    std::cout << book.cancelOrder(1) << "\n";
    std::cout << book.cancelOrder(2) << "\n";

    std::cout << book.getBestBid().has_value() << "\n";
    std::cout << book.getBestAsk().has_value() << "\n";
    std::cout << book.getSpread().has_value() << "\n";
    std::cout << book.getQuantityAtBestBid().has_value() << "\n";

    // Reuse the empty order book
    book.addOrder({3, true, 10000, 100});
    book.addOrder({4, false, 10000, 100});

    std::cout << book.cancelOrder(3) << "\n";
    std::cout << book.cancelOrder(4) << "\n";
}