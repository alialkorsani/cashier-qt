#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <QObject>

struct OrderItem
{
  int  id;
  QString  name;
  int itemId;
  int  categoryId;
  int  count;
  QString  notes;
  float  price;
   int  orderId;
  int  discount;

};


#endif // ORDERITEM_H
