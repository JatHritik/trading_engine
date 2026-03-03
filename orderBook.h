#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include <map>
#include <deque>
#include <unordered_map>
#include <vector>
#include <functional>
#include <climits>
#include "memory_pool.h"
#include "order.h"
#include "trade.h"

class OrderBook {

private:

    // price -> queue of orders
    std::map<double,std::deque<Order>,std::greater<double>> bids;
    std::map<double,std::deque<Order>> asks;

    std::unordered_map<int,Order> orderLookup;

    std::vector<Trade> tradeHistory;
    MemoryPool<Order> orderPool;

    // best prices
    double bestBid = -1;
    double bestAsk = 1e9;

    // latency stats
    long totalLatency = 0;
    long minLatency = LONG_MAX;
    long maxLatency = 0;
    long orderCount = 0;

public:

    void addOrder(Order order);
    void cancelOrder(int orderId);
    void matchLimitOrder(Order &order);
    void printOrderBook();
    void printTradeHistory();
    void printOrderBookDepth();

    void publishTrade(int buyId,int sellId,double price,int qty);

    void printLatencyStats();
    void displayVisualizer();   
     
};

#endif