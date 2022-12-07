#ifndef ORDERITEMSLIST_H
#define ORDERITEMSLIST_H

#include "backend/components/orderItems/orderitem.h"
#include <QObject>
#include <QVector>
#include <QSqlQuery>
#include <QSqlError>

class OrderItemsList : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int orderId READ orderId WRITE setOrderId NOTIFY orderIdChanged)

public:
    explicit OrderItemsList(QObject *parent = nullptr);
   QVector<OrderItem> items() const;

    int orderId() const;
    void setOrderId(int newOrderId);



signals:

    void orderIdChanged();
    void preOrderChanged();
    void postOrderChanged();
private:

    QVector<OrderItem> mItems;
    int m_orderId;
};

#endif // ORDERITEMSLIST_H
