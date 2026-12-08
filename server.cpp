#include "MarketSimulator.hpp"
#include <thread>
#include <chrono>
#include <atomic>
#include "OrderBook.hpp"
#include <mutex>
#include <iostream>
#include <httplib.h>
#include <string>
#include <exception>
#include <nlohmann/json.hpp>

int main() {
    httplib::Server server;
    OrderBook book;
    std::mutex bookMutex;
    MarketSimulator simulator(book);

    server.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        nlohmann::json response = {{"status", "ok"}};

        res.set_content(response.dump(), "application/json");
    });

    server.Get("/orderbook", [&](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(bookMutex);

        nlohmann::json response = {{"bids", book.getBids()}, {"asks", book.getAsks()}};

        res.set_content(response.dump(), "application/json");
    });

    server.Post("/orders", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = nlohmann::json::parse(req.body);

            bool isBuy = body.at("isBuy").get<bool>();
            int price = body.at("price").get<int>();
            int quantity = body.at("quantity").get<int>();

            std::lock_guard<std::mutex> lock(bookMutex);

            auto orderId = book.addOrder(isBuy, price, quantity);

            if (!orderId.has_value()) {
                res.status = 400;
                res.set_content(R"({"error":"Invalid order"})", "application/json");
                return;
            }

            nlohmann::json response = {{"accepted", true}, {"orderId", orderId.value()}};

            res.status = 201;
            res.set_content(response.dump(), "application/json");
        } catch (const nlohmann::json::exception&) {
            res.status = 400;
            res.set_content(R"({"error":"Invalid JSON request"})", "application/json");
        }
    });

    server.Get("/trades", [&](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(bookMutex);

        nlohmann::json response = nlohmann::json::array();

        for (const auto& trade : book.getTrades()) {
            response.push_back({{"id", trade.id},
                                {"buyOrderId", trade.buyOrderId},
                                {"sellOrderId", trade.sellOrderId},
                                {"price", trade.price},
                                {"quantity", trade.quantity}});
        }

        res.set_content(response.dump(), "application/json");
    });

    server.Delete(R"(/orders/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int orderId;

        try {
            orderId = std::stoi(req.matches[1].str());
        } catch (const std::exception&) {
            res.status = 400;
            res.set_content(R"({"error":"Invalid order ID"})", "application/json");
            return;
        }

        std::lock_guard<std::mutex> lock(bookMutex);

        if (!book.cancelOrder(orderId)) {
            res.status = 404;
            res.set_content(R"({"error":"Order not found"})", "application/json");
            return;
        }

        nlohmann::json response = {{"cancelled", true}, {"orderId", orderId}};

        res.set_content(response.dump(), "application/json");
    });

    server.Get("/orders", [&](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(bookMutex);

        nlohmann::json response = nlohmann::json::array();

        for (const auto& order : book.getActiveOrders()) {
            response.push_back(
                {{"id", order.id}, {"isBuy", order.isBuy}, {"price", order.price}, {"quantity", order.quantity}});
        }

        res.set_content(response.dump(), "application/json");
    });

    std::cout << "Server running on http://localhost:8080\n";

    std::atomic<bool> running(true);

    std::thread simulationThread([&]() {
        while (running.load()) {
            {
                std::lock_guard<std::mutex> lock(bookMutex);
                simulator.tick();
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(2000));
        }
    });

    server.listen("127.0.0.1", 8080);

    running.store(false);
    simulationThread.join();

    server.listen("127.0.0.1", 8080);
}