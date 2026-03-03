#include "trade.h"

Trade::Trade(int buyId, int sellId, double price, int quantity)
{
    buyOrderId = buyId;
    sellOrderId = sellId;
    this->price = price;
    this->quantity = quantity;
}

