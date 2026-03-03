#ifndef COMPARATOR_H
#define COMPARATOR_H

#include "order.h"

struct BuyComparator {

    bool operator()(const Order& a, const Order& b) const
    {
        if(a.price == b.price)
            return a.timestamp > b.timestamp;

        return a.price < b.price;
    }
};

struct SellComparator {

    bool operator()(const Order& a, const Order& b) const
    {
        if(a.price == b.price)
            return a.timestamp > b.timestamp;

        return a.price > b.price;
    }
};

#endif