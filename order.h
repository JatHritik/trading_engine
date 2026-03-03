#ifndef ORDER_H
#define ORDER_H

#include <string>

using namespace std;

class Order {
public:

    int id;
    string side;
    string type;
    double price;
    int quantity;
    long timestamp;

    Order() {}

    Order(int id,string side,string type,double price,int quantity,long timestamp);
};

#endif