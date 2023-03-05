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
   QString status;
   QString coupon;
   float subtotalPrice;
};
#endif // ORDER_H
