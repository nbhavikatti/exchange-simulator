#include <iostream>
#include <vector>
#include <deque>
#include <limits>
#include <map>
#include <iterator>

struct Order {
    int id;
    bool isBuy;
    int price;
    int quantity;
};

class OrderBook {
    private:
        std::map<int, std::deque<Order>> bids;
        std::map<int, std::deque<Order>> asks;

    public:
        void addOrder(Order order) {
            if (order.isBuy) {
                while (order.quantity > 0 && !asks.empty() && getBestAsk() <= order.price) {
                    Order& bestAsk = asks.begin()->second.front();
                    int tradeQ = std::min(order.quantity, bestAsk.quantity);
                    std::cout << "Trade: " << tradeQ << " shares at " << bestAsk.price << "\n";
                    bestAsk.quantity -= tradeQ;
                    order.quantity -= tradeQ;
                    if (bestAsk.quantity == 0) {
                        asks.begin()->second.pop_front();
                        if (asks.begin()->second.empty()) {
                            asks.erase(asks.begin());
                        }
                    }
                }
                if (order.quantity > 0) {
                    bids[order.price].push_back(order);
                }
            } 
            
            else {
                while (order.quantity > 0 && !bids.empty() && getBestBid() >= order.price) {
                    Order& bestBid = bids.rbegin()->second.front();
                    int tradeQ = std::min(order.quantity, bestBid.quantity);
                    std::cout << "Trade: " << tradeQ << " shares at " << bestBid.price << "\n";
                    bestBid.quantity -= tradeQ;
                    order.quantity -= tradeQ;
                    if (bestBid.quantity == 0) {
                        bids.rbegin()->second.pop_front();
                        if (bids.rbegin()->second.empty()) {
                            bids.erase(std::prev(bids.end()));
                        }
                    }
                }
                if (order.quantity > 0) {
                    asks[order.price].push_back(order);
                }
            }
        }

        int getBestBid() const {
            return bids.rbegin()->first;
        }

        int getBestAsk() const {
            return asks.begin()->first;
        }

        int getSpread() const {
            return getBestAsk() - getBestBid();
        }

        int getQuantityAtBestBid() const {
            int qAtBB = 0;
            for (const Order& o : bids.rbegin()->second) {
                qAtBB += o.quantity;
            }
            return qAtBB;
        }
};

int main() {
    Order order1 = {1, true, 10050, 200};
    Order order2 = {2, false, 10125, 150};
    Order order3 = {3, true, 9975, 300};
    Order order4 = {4, true, 10050, 100};
    Order order5 = {5, false, 10150, 100};
    Order order6 = {6, false, 10200, 200};
    Order order7 = {7, true, 10150, 300};
    Order order8 = {8, false, 10050, 275};

    OrderBook book;

    book.addOrder(order1);
    book.addOrder(order2);
    book.addOrder(order3);
    book.addOrder(order4);
    book.addOrder(order5);
    book.addOrder(order6);
    book.addOrder(order7);
    book.addOrder(order8);

    std::cout << "Best bid: " << book.getBestBid() << "\n";
    std::cout << "Best ask: " << book.getBestAsk() << "\n";
    std::cout << "Spread: " << book.getSpread() << "\n";
    std::cout << "Total quantity at best bid: " << book.getQuantityAtBestBid() << "\n";

    return 0;
}