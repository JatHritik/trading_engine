#include "orderBook.h"
#include <iostream>
#include <chrono>
#include <algorithm>
#include <iomanip>

using namespace std;

void OrderBook::publishTrade(int buyId,int sellId,double price,int qty)
{
    cout<<"TRADE FEED -> "
        <<"BUY:"<<buyId
        <<" SELL:"<<sellId
        <<" PRICE:"<<price
        <<" QTY:"<<qty
        <<endl;
}

void OrderBook::matchLimitOrder(Order &order)
{
    if(order.side == "BUY")
    {
        while(order.quantity > 0 && !asks.empty())
        {
            auto bestAskIt = asks.begin();

            if(order.price < bestAskIt->first)
                break;

            Order &sell = bestAskIt->second.front();

            int qty = min(order.quantity, sell.quantity);

            tradeHistory.push_back(
                Trade(order.id, sell.id, bestAskIt->first, qty)
            );

            publishTrade(order.id,sell.id,bestAskIt->first,qty);

            order.quantity -= qty;
            sell.quantity -= qty;

            if(sell.quantity == 0)
                bestAskIt->second.pop_front();

            if(bestAskIt->second.empty())
                asks.erase(bestAskIt);
        }
    }
    else
    {
        while(order.quantity > 0 && !bids.empty())
        {
            auto bestBidIt = bids.begin();

            if(order.price > bestBidIt->first)
                break;

            Order &buy = bestBidIt->second.front();

            int qty = min(order.quantity, buy.quantity);

            tradeHistory.push_back(
                Trade(buy.id, order.id, bestBidIt->first, qty)
            );

            publishTrade(buy.id,order.id,bestBidIt->first,qty);

            order.quantity -= qty;
            buy.quantity -= qty;

            if(buy.quantity == 0)
                bestBidIt->second.pop_front();

            if(bestBidIt->second.empty())
                bids.erase(bestBidIt);
        }
    }
}

void OrderBook::addOrder(Order order)
{
    auto start = chrono::high_resolution_clock::now();

    orderLookup[order.id] = order;

    /* -------- MARKET ORDER -------- */

    if(order.type == "MARKET")
    {
        if(order.side == "BUY")
        {
            while(order.quantity > 0 && !asks.empty())
            {
                auto bestAskIt = asks.begin();
                Order &sell = bestAskIt->second.front();

                int qty = min(order.quantity, sell.quantity);

                tradeHistory.push_back(
                    Trade(order.id,sell.id,bestAskIt->first,qty)
                );

                publishTrade(order.id,sell.id,bestAskIt->first,qty);

                order.quantity -= qty;
                sell.quantity -= qty;

                if(sell.quantity == 0)
                    bestAskIt->second.pop_front();

                if(bestAskIt->second.empty())
                    asks.erase(bestAskIt);
            }
        }
        else
        {
            while(order.quantity > 0 && !bids.empty())
            {
                auto bestBidIt = bids.begin();
                Order &buy = bestBidIt->second.front();

                int qty = min(order.quantity,buy.quantity);

                tradeHistory.push_back(
                    Trade(buy.id,order.id,bestBidIt->first,qty)
                );

                publishTrade(buy.id,order.id,bestBidIt->first,qty);

                order.quantity -= qty;
                buy.quantity -= qty;

                if(buy.quantity == 0)
                    bestBidIt->second.pop_front();

                if(bestBidIt->second.empty())
                    bids.erase(bestBidIt);
            }
        }
    }

    /* -------- IOC ORDER -------- */

    else if(order.type == "IOC")
    {
        bool matched = false;

        if(order.side == "BUY")
        {
            while(order.quantity > 0 && !asks.empty())
            {
                auto bestAskIt = asks.begin();

                if(order.price < bestAskIt->first)
                    break;

                Order &sell = bestAskIt->second.front();

                matched = true;

                int qty = min(order.quantity,sell.quantity);

                tradeHistory.push_back(
                    Trade(order.id,sell.id,bestAskIt->first,qty)
                );

                publishTrade(order.id,sell.id,bestAskIt->first,qty);

                order.quantity -= qty;
                sell.quantity -= qty;

                if(sell.quantity == 0)
                    bestAskIt->second.pop_front();

                if(bestAskIt->second.empty())
                    asks.erase(bestAskIt);
            }
        }

        if(!matched)
            cout<<"IOC Order cancelled\n";
    }

    /* -------- FOK ORDER -------- */

    else if(order.type == "FOK")
    {
        int total = 0;

        if(order.side == "BUY")
        {
            for(auto &level : asks)
            {
                if(level.first > order.price)
                    break;

                for(auto &o : level.second)
                    total += o.quantity;

                if(total >= order.quantity)
                    break;
            }

            if(total < order.quantity)
            {
                cout<<"FOK Order cancelled\n";
                return;
            }

            addOrder(
                Order(order.id,order.side,"MARKET",
                      order.price,order.quantity,order.timestamp)
            );
        }
    }

    /* -------- LIMIT ORDER -------- */

    else
    {
        matchLimitOrder(order);

        if(order.quantity > 0)
        {
            if(order.side == "BUY")
            {
                bids[order.price].push_back(order);

                if(order.price > bestBid)
                    bestBid = order.price;
            }
            else
            {
                asks[order.price].push_back(order);

                if(order.price < bestAsk)
                    bestAsk = order.price;
            }
        }
    }

    auto end = chrono::high_resolution_clock::now();

    long latency =
    chrono::duration_cast<chrono::microseconds>(end-start).count();

    totalLatency += latency;
    orderCount++;

    if(latency < minLatency) minLatency = latency;
    if(latency > maxLatency) maxLatency = latency;
}

/* -------- CANCEL ORDER -------- */

void OrderBook::cancelOrder(int orderId)
{
    if(orderLookup.find(orderId)==orderLookup.end())
    {
        cout<<"Order not found\n";
        return;
    }

    Order order = orderLookup[orderId];

    if(order.side=="BUY")
    {
        auto itLevel = bids.find(order.price);

        if(itLevel!=bids.end())
        {
            auto &queue = itLevel->second;

            for(auto it=queue.begin(); it!=queue.end(); it++)
            {
                if(it->id == orderId)
                {
                    queue.erase(it);
                    break;
                }
            }

            if(queue.empty())
                bids.erase(itLevel);
        }
    }
    else
    {
        auto itLevel = asks.find(order.price);

        if(itLevel!=asks.end())
        {
            auto &queue = itLevel->second;

            for(auto it=queue.begin(); it!=queue.end(); it++)
            {
                if(it->id == orderId)
                {
                    queue.erase(it);
                    break;
                }
            }

            if(queue.empty())
                asks.erase(itLevel);
        }
    }

    orderLookup.erase(orderId);

    if(bids.empty())
        bestBid = -1;
    else
        bestBid = bids.begin()->first;

    if(asks.empty())
        bestAsk = 1e9;
    else
        bestAsk = asks.begin()->first;

    cout<<"Order "<<orderId<<" cancelled\n";
}

/* -------- PRINT ORDER BOOK -------- */

void OrderBook::printOrderBook()
{
    cout<<"\nBUY ORDERS\n";

    for(auto &level : bids)
        for(auto &order : level.second)
            cout<<order.id<<" "<<order.price<<" "<<order.quantity<<endl;

    cout<<"\nSELL ORDERS\n";

    for(auto &level : asks)
        for(auto &order : level.second)
            cout<<order.id<<" "<<order.price<<" "<<order.quantity<<endl;
}

void OrderBook::printTradeHistory()
{
    cout<<"\nTRADE HISTORY\n";

    for(auto &t : tradeHistory)
        cout<<t.buyOrderId<<" "
            <<t.sellOrderId<<" "
            <<t.price<<" "
            <<t.quantity<<endl;
}

void OrderBook::printOrderBookDepth()
{
    cout<<"\nORDER BOOK DEPTH\n";

    cout<<"\nBUY SIDE\n";

    for(auto &level : bids)
    {
        int total=0;

        for(auto &o : level.second)
            total+=o.quantity;

        cout<<level.first<<" "<<total<<endl;
    }

    cout<<"\nSELL SIDE\n";

    for(auto &level : asks)
    {
        int total=0;

        for(auto &o : level.second)
            total+=o.quantity;

        cout<<level.first<<" "<<total<<endl;
    }
}

void OrderBook::printLatencyStats()
{
    cout<<"\n=========================\n";
    cout<<"LATENCY STATISTICS\n";

    cout<<"Orders processed: "<<orderCount<<endl;

    if(orderCount>0)
    {
        cout<<"Min latency: "<<minLatency<<" us\n";
        cout<<"Max latency: "<<maxLatency<<" us\n";

        cout<<"Average latency: "
            <<(double)totalLatency/orderCount
            <<" us\n";
    }

    cout<<"=========================\n";
}

/* -------- VISUALIZER -------- */

void OrderBook::displayVisualizer()
{
    cout<<"\n==============================\n";
    cout<<"        LIVE ORDER BOOK\n";
    cout<<"==============================\n";

    cout<<"BUY SIDE         | SELL SIDE\n";
    cout<<"Price  Qty       | Price  Qty\n";
    cout<<"--------------------------------\n";

    auto bidIt = bids.begin();
    auto askIt = asks.begin();

    while(bidIt!=bids.end() || askIt!=asks.end())
    {
        if(bidIt!=bids.end())
        {
            int total=0;

            for(auto &o : bidIt->second)
                total+=o.quantity;

            cout<<setw(6)<<bidIt->first
                <<setw(6)<<total;

            bidIt++;
        }
        else
            cout<<"            ";

        cout<<" | ";

        if(askIt!=asks.end())
        {
            int total=0;

            for(auto &o : askIt->second)
                total+=o.quantity;

            cout<<setw(6)<<askIt->first
                <<setw(6)<<total;

            askIt++;
        }

        cout<<endl;
    }

    cout<<"==============================\n";
}