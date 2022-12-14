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
#include "order.h"



class OrderList : public QObject
{
    Q_OBJECT
public:
    explicit OrderList(QObject *parent = nullptr);

    QVector<Order> items() const;

signals:
      void preItemAppended();
      void postItemAppended();
      void preItemRemoved(int index);
      void postItemRemoved();
      void dataChanged();
public slots:
    void appendItem(Order order);
    bool setItemAt(int index,Order &item);
    void removeCompletedItem();

private:

    QVector<Order> mItems;

};

#endif // ORDERLIST_H
