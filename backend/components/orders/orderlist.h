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
#include "orderitem.h"

class OrderList : public QObject
{
    Q_OBJECT
public:
    explicit OrderList(QObject *parent = nullptr);

    QVector<OrderItem> items() const;
      bool setItemAt(int index,OrderItem &item);
signals:
      void preItemAppended();
      void postItemAppended();

      void preItemRemoved(int index);
      void postItemRemoved();
public slots:
    void appendItem(OrderItem item);
    void removeCompletedItem();
private:

    QVector<OrderItem> mItems;

};

#endif // ORDERLIST_H
