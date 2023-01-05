#ifndef ORDER_H
#define ORDER_H

#include <QObject>

struct Order
{
   int id;
   float totalPrice;
   QString date;
   int orderNumber;
   float  discount;
   QString orderType;
    float  taxes;

};
#endif // ORDER_H
