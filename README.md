# Exchange Simulator

An interactive financial exchange simulator featuring a C++20 limit order book, a price-time priority matching engine, a REST API, and a React/TypeScript trading dashboard. The simulator generates synthetic market activity while allowing users to submit and cancel orders manually.

## Features

- Price-time priority (FIFO within each price level) order matching
- Partial and full executions at the resting order's price
- Order cancellation using a hash-based order index
- Aggregated market depth, best bid, best ask, and bid-ask spread
- Active orders and executed trade history
- Interactive limit order submission and cancellation
- Background market simulation with randomized orders, cancellations, and reference-price movements
- Mutex-protected access to shared order book state
- Automatically refreshed trading dashboard

## Architecture

```mermaid
flowchart TD
    UI[React / TypeScript Dashboard] <-->|HTTP / JSON| API[C++ REST API]
    API --> M[Shared Mutex]
    SIM[Background Market Simulator] --> M
    M --> OB[C++ Limit Order Book]
    OB --> B[Bid and Ask Price Levels]
    OB --> I[Order Index]
    OB --> T[Trade History]
```

### Matching engine

The order book maintains separate ordered maps for bids and asks. Each price level contains a doubly linked list of resting orders and an aggregate remaining quantity. An unordered map associates each active order ID with iterators to its price level and individual order, enabling direct cancellation without scanning the book.

Incoming buy orders match against the lowest available ask; incoming sell orders match against the highest available bid. Orders at the same price are matched in arrival order. Any unfilled quantity rests in the book. Prices are represented as integer cents to avoid floating-point price comparisons.

| Data structure | Purpose |
| --- | --- |
| `std::map` | Ordered bid and ask price levels |
| `std::list` | FIFO orders within each price level |
| `std::unordered_map` | Order ID to iterator lookup |
| `std::vector` | Executed trade history and simulated order IDs |

Best-price lookup is O(1) using map endpoints. Inserting a resting order requires O(log P) price-level lookup, where P is the number of price levels. Cancellation is expected O(1) using the hash index and iterator-based erasure (map iterator erasure is amortized constant time). Matching cost depends on the number of orders and price levels touched. These are algorithmic complexity estimates, not measured latency or throughput.

### Market simulation

A background thread periodically submits randomized buy and sell limit orders or attempts to cancel previously generated orders. A moving reference price introduces price variation. Simulated order IDs are removed from the tracking vector using swap-and-pop, avoiding linear-time shifts.

The simulator and HTTP request handlers share the same order book and mutex. The thread releases the mutex before sleeping. Market activity is synthetic and does not represent live exchange data or a calibrated market model.

## Technology stack

- **Backend:** C++20, cpp-httplib, nlohmann/json
- **Frontend:** React, TypeScript, Vite, CSS
- **Concurrency:** `std::thread`, `std::mutex`, `std::atomic`

## Getting started

The following commands assume macOS with Homebrew, a C++20-capable compiler, and Node.js/npm installed. Run backend commands from the repository root.

### Backend

```bash
brew install cpp-httplib nlohmann-json

clang++ -std=c++20 -Wall -Wextra \
  server.cpp OrderBook.cpp MarketSimulator.cpp \
  -I$(brew --prefix cpp-httplib)/include \
  -I$(brew --prefix nlohmann-json)/include \
  -o server

./server
```

The backend listens on `http://localhost:8080`.

### Frontend

In a separate terminal, from the repository root:

```bash
cd frontend
npm install
npm run dev
```

Open `http://localhost:5173` in your browser. The Vite development proxy forwards API requests to the C++ backend.

## REST API

| Method | Endpoint | Description |
| --- | --- | --- |
| GET | `/health` | Check server availability |
| GET | `/orderbook` | Retrieve aggregated bids and asks |
| GET | `/orders` | Retrieve currently resting orders |
| POST | `/orders` | Submit a limit order |
| DELETE | `/orders/{id}` | Cancel an active order |
| GET | `/trades` | Retrieve executed trades |

Example: submit a buy limit order for 100 units at $100.50.

```bash
curl -X POST http://localhost:8080/orders \
  -H 'Content-Type: application/json' \
  -d '{"isBuy":true,"price":10050,"quantity":100}'
```

API prices are expressed in integer cents; the dashboard displays dollar prices. The background simulator may execute an order immediately or before a subsequent request.

## Testing

Run the standalone matching engine tests:

```bash
clang++ -std=c++20 -Wall -Wextra main.cpp OrderBook.cpp -o exchange
./exchange
```

Run the standalone market simulation test:

```bash
clang++ -std=c++20 -Wall -Wextra \
  simulation_test.cpp MarketSimulator.cpp OrderBook.cpp \
  -o simulation_test
./simulation_test
```

## Project structure

```text
exchange-simulator/
├── OrderBook.hpp
├── OrderBook.cpp
├── MarketSimulator.hpp
├── MarketSimulator.cpp
├── server.cpp
├── main.cpp
├── simulation_test.cpp
├── frontend/
│   └── src/
│       ├── App.tsx
│       ├── App.css
│       ├── api.ts
│       └── types.ts
└── README.md
```

## Roadmap

- [ ] Start/pause controls and adjustable simulation speed
- [ ] Improved liquidity generation and simulated trader behavior
- [ ] Live trade-price chart and market statistics
- [ ] Bounded history and improved dashboard scrolling
- [ ] Matching engine throughput and latency benchmarks
- [ ] Persistent storage
- [ ] Public deployment

## Current limitations

This is an educational exchange simulator, not a production trading system. State is stored in memory and resets when the server restarts. The simulation may develop substantial order book imbalances, and order tracking and trade history can grow over time. The current implementation does not provide authentication, real market connectivity, or measured performance guarantees.
