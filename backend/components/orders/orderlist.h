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
#include "../settings/settings.h"


class OrderList : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap filterData READ filterData WRITE setFilterData NOTIFY filterDataChanged)
    Q_PROPERTY(float totalIncome READ totalIncome WRITE setTotalIncome NOTIFY totalIncomeChanged)
    Q_PROPERTY(float totalTaxes READ totalTaxes WRITE setTotalTaxes NOTIFY totalTaxesChanged)
public:
    explicit OrderList(QObject *parent = nullptr);

    QVector<Order> items() const;

    const QVariantMap &filterData() const;
    void setFilterData(const QVariantMap &newFilterData);
    float totalIncome() const;
    void setTotalIncome(float newTotalIncome);
    float totalTaxes() const;
    void setTotalTaxes(float newTotalTaxes);

signals:
      void preItemAppended();
      void postItemAppended();
      void preItemRemoved(int index);
      void postItemRemoved();
      void dataChanged();
      void filterDataChanged();
      void totalIncomeChanged();
      void totalTaxesChanged();


public slots:
    void appendItem(Order order);
    bool setItemAt(int index,Order &item);
    void cancelOrder(int index);
    void removeItemAt(int index);
    void removeCompletedItem();

private:

    QVector<Order> mItems;
    QVariantMap m_filterData;
    float m_totalIncome=0;
    float m_totalTaxes=0;
    Settings *settings = Settings::getInstance();

};

#endif // ORDERLIST_H
