#ifndef ORDERLIST_H
#define ORDERLIST_H

#include <QObject>
#include <QVector>
#include <QSqlQuery>
#include <QSqlError>
#include <QPixmap>
#include <QByteArray>
#include <QUrl>
#include <QBuffer>


struct Order
{
   QString id;
   float totalPrice;
   QString date;
   int orderNumber;
   float  discount;
   QString orderType;

};
class OrderList : public QObject
{
    Q_OBJECT
public:
    explicit OrderList(QObject *parent = nullptr);

    QVector<Order> items() const;
      bool setItemAt(int index,Order &item);
signals:
      void preItemAppended();
      void postItemAppended();

      void preItemRemoved(int index);
      void postItemRemoved();
public slots:
    void appendItem(Order item);
    void removeCompletedItem();
private:

    QVector<Order> mItems;

};

#endif // ORDERLIST_H
