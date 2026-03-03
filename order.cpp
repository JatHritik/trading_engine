#include "order.h"

Order::Order(int id,string side,string type,double price,int quantity,long timestamp)
{
    this->id = id;
    this->side = side;
    this->type = type;
    this->price = price;
    this->quantity = quantity;
    this->timestamp = timestamp;
}