#ifndef MARKET_SIMULATOR_H
#define MARKET_SIMULATOR_H

#include <iostream>
#include <random>
#include <chrono>

#include "orderBook.h"

class MarketSimulator
{
public:

    void run(OrderBook &book, int seconds)
    {
        std::random_device rd;
        std::mt19937 gen(rd());

        std::uniform_int_distribution<> sideDist(0,1);
        std::uniform_int_distribution<> priceDist(100,110);
        std::uniform_int_distribution<> qtyDist(1,50);

        int orderId = 1;

        auto start = std::chrono::high_resolution_clock::now();

        while(true)
        {
            auto now = std::chrono::high_resolution_clock::now();

            auto elapsed =
            std::chrono::duration_cast<std::chrono::seconds>(now - start);

            if(elapsed.count() >= seconds)
                break;

            std::string side = sideDist(gen) ? "BUY" : "SELL";
            int price = priceDist(gen);
            int qty = qtyDist(gen);

            Order order(orderId, side, "LIMIT", price, qty, orderId);

           book.addOrder(order);
book.displayVisualizer();

            orderId++;

            // FAKE MARKET DELAY
            for(volatile int i=0;i<10000000;i++);
        }
    }
};

#endif