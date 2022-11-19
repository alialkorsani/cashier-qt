#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <QObject>

struct OrderItem
{
  QString  id;
  QString  name;
  QString itemId;
  QString  categoryName;
  QString  categoryId;
  int  count;
  QString  notes;
  int  price;
  int  discount;
};


#endif // ORDERITEM_H
