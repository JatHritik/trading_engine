# 📈 C++ Trading Matching Engine

A high-performance **Order Matching Engine** in C++ — simulating how real stock exchanges (NSE/NYSE) match buy and sell orders.

> **127,065 orders/second** on commodity hardware.

---

## What It Does

When you place an order on a stock exchange, a **Matching Engine** decides:
- Which buyer matches with which seller?
- At what price?
- Which order gets priority?

This project implements exactly that — with real exchange-level concepts.

---

## Project Files

| File | Purpose |
|------|---------|
| `order.h / .cpp` | Order data: id, side, type, price, qty, timestamp |
| `trade.h / .cpp` | Trade record: what matched, at what price |
| `comparator.h` | Price-Time priority (highest buy / lowest sell first) |
| `memory_pool.h` | Pre-allocated 1M slots — no heap allocation |
| `lockfree_queue.h` | Lock-free circular queue using `std::atomic` |
| `market_simulator.h` | Time-based random order generator + live visualizer |
| `orderBook.h / .cpp` | **Core engine** — matching, cancellation, stats |
| `main.cpp` | Entry point — 3 modes |

---

## Order Types Supported

| Type | Behaviour |
|------|-----------|
| **LIMIT** | Match immediately if possible, else queue at price level |
| **MARKET** | Execute instantly at best available price |
| **IOC** | Fill what you can right now, cancel the rest |
| **FOK** | Fill everything or cancel entirely |

---

## Key Features

- **Price-Time Priority** — highest buy / lowest sell first; ties broken by timestamp
- **matchLimitOrder()** — limit orders try to match before queuing
- **bestBid / bestAsk** — live tracked, updated on every add/cancel
- **cancelOrder()** — O(1) lookup via `unordered_map`, cleans up empty levels
- **Lock-Free Queue** — `std::atomic` head/tail, no mutex
- **Memory Pool** — 1M pre-allocated slots, O(1) alloc
- **Live Visualizer** — real-time terminal order book display
- **Latency tracking** — per-order microsecond measurement (min/max/avg)

---

## 3 Simulation Modes

**1. Demo Mode** — step-by-step walkthrough of all order types + cancel

**2. HFT Simulation (Lock-Free Queue)**
```
100,000 orders → LockFreeQueue → OrderBook
Result: 127,065 orders/sec | Avg latency: 755 μs
```

**3. Market Data Simulation**
```
10-second live feed → random LIMIT orders → real-time visualizer
```

Live visualizer output:
```
==============================
        LIVE ORDER BOOK
==============================
BUY SIDE         | SELL SIDE
Price  Qty       | Price  Qty
--------------------------------
   104    93 |    105    49
   103     5 |    108    28
   102   299 |    109   170
==============================
```

---

## Compile & Run

```bash
g++ main.cpp order.cpp orderBook.cpp trade.cpp -O2 -std=c++17 -o engine
./engine
```

---

## Tech Stack

C++17 · `std::map` · `std::deque` · `std::unordered_map` · `std::atomic` · `std::chrono`
