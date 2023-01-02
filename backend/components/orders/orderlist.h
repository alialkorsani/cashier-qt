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
#include <QVariantMap>
#include <QDateTime>
#include <QTime>


class OrderList : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap filterData READ filterData WRITE setFilterData CONSTANT)
public:
    explicit OrderList(QObject *parent = nullptr);

    QVector<Order> items() const;

    const QVariantMap &filterData() const;
    void setFilterData(const QVariantMap &newFilterData);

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

    QVariantMap m_filterData;
};

#endif // ORDERLIST_H
