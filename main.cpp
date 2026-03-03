#include <iostream>
#include <chrono>
#include <random>

#include "orderBook.h"
#include "lockfree_queue.h"
#include "market_simulator.h"

using namespace std;

/* ---------------- DEMO MODE ---------------- */

void demoMode()
{
    OrderBook book;

    cout << "\nADDING LIMIT ORDERS\n";

    book.addOrder(Order(1,"BUY","LIMIT",105,100,1));
    book.addOrder(Order(2,"BUY","LIMIT",104,50,2));
    book.addOrder(Order(3,"SELL","LIMIT",106,40,3));

    book.printOrderBook();

    cout << "\nMARKET ORDER\n";

    book.addOrder(Order(4,"BUY","MARKET",0,60,4));

    cout << "\nIOC ORDER TEST\n";

    book.addOrder(Order(5,"BUY","IOC",105,30,5));

    cout << "\nFOK ORDER TEST\n";

    book.addOrder(Order(6,"BUY","FOK",105,200,6));

    cout << "\nCancel Order\n";

    book.cancelOrder(2);

    book.printOrderBook();
    book.printTradeHistory();
    book.printOrderBookDepth();
}

/* ---------------- HFT LOCK-FREE SIMULATION ---------------- */

void hftSimulation()
{
    const int NUM_ORDERS = 100000;

    LockFreeQueue<Order> queue;
    OrderBook book;

    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<> sideDist(0,1);
    uniform_int_distribution<> priceDist(100,110);
    uniform_int_distribution<> qtyDist(1,100);

    auto start = chrono::high_resolution_clock::now();

    /* PRODUCER */

    for(int i=1;i<=NUM_ORDERS;i++)
    {
        string side = sideDist(gen) ? "BUY" : "SELL";
        int price = priceDist(gen);
        int qty = qtyDist(gen);

        Order order(i,side,"LIMIT",price,qty,i);

        queue.push(order);
    }

    /* CONSUMER */

    Order order;

    while(queue.pop(order))
    {
        book.addOrder(order);
    }

    auto end = chrono::high_resolution_clock::now();

    auto duration =
    chrono::duration_cast<chrono::milliseconds>(end - start);

    cout << "\n==============================\n";
    cout << "LOCK-FREE HFT SIMULATION\n";
    cout << "Orders Processed: " << NUM_ORDERS << endl;
    cout << "Total Time: " << duration.count() << " ms\n";

    double throughput =
    (double)NUM_ORDERS /
    ((double)duration.count() / 1000.0);

    cout << "Throughput: "
         << throughput
         << " orders/sec\n";

    book.printLatencyStats();

    cout << "==============================\n";
}

/* ---------------- MARKET DATA SIMULATION ---------------- */

void marketSimulation()
{
    OrderBook book;
    MarketSimulator simulator;

    cout << "\nRunning Market Data Simulation...\n";

    simulator.run(book,10);

    cout << "\nFINAL ORDER BOOK\n";

    book.printOrderBookDepth();
    book.printTradeHistory();
    book.printLatencyStats();
}

/* ---------------- MAIN ---------------- */

int main()
{
    cout << "==============================\n";
    cout << "C++ Trading Matching Engine\n";
    cout << "==============================\n";

    cout << "1. Demo Mode\n";
    cout << "2. HFT Simulation (Lock-Free Queue)\n";
    cout << "3. Market Data Simulation\n";

    cout << "Choose option: ";

    int choice;
    cin >> choice;

    if(choice == 1)
        demoMode();

    else if(choice == 2)
        hftSimulation();

    else if(choice == 3)
        marketSimulation();

    else
        cout << "Invalid option\n";

    return 0;
}