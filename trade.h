#ifndef TRADE_H
#define TRADE_H

class Trade {
public:
    int buyOrderId;
    int sellOrderId;
    double price;
    int quantity;

    Trade(int buyId, int sellId, double price, int quantity);
};

#endif