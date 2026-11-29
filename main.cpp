#include <iostream>
#include <vector>
#include <limits>
#include <map>

struct Order {
    int id;
    bool isBuy;
    int price;
    int quantity;
};

class OrderBook {
    private:
        std::map<int, std::vector<Order>> bids;
        std::map<int, std::vector<Order>> asks;

    public:
        void addOrder(const Order& order) {
            if (order.isBuy) {
                bids[order.price].push_back(order);
            } else {
                asks[order.price].push_back(order);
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

    OrderBook book;

    book.addOrder(order1);
    book.addOrder(order2);
    book.addOrder(order3);
    book.addOrder(order4);

    std::cout << "Best bid: " << book.getBestBid() << "\n";
    std::cout << "Best ask: " << book.getBestAsk() << "\n";
    std::cout << "Spread: " << book.getSpread() << "\n";
    std::cout << "Total quantity at best bid: " << book.getQuantityAtBestBid() << "\n";

    return 0;
}