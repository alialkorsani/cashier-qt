#ifndef CURRENTORDERLIST_H
#define CURRENTORDERLIST_H

#include <QObject>
#include <QVector>
#include <QSqlQuery>
#include <QSqlError>
#include <QPixmap>
#include <QByteArray>
#include <QUrl>
#include <QBuffer>
#include <QVector>
#include <QVariantMap>
#include <QDateTime>
#include <QPrinter>
#include <QTextDocument>
#include<QDir>
#include<QDebug>
#include <QMap>

#include "../orderItems/orderitem.h"
#include "../orders/order.h"
#include "../settings/settings.h"
#include "../coupons/couponlist.h"
#include "../printer/printer.h"

class OrderList;


class CurrentOrderList : public QObject
{

    Q_OBJECT
    Q_PROPERTY(float totalPrice READ totalPrice WRITE setTotalPrice NOTIFY totalPriceChanged)
    Q_PROPERTY(QString orderType READ orderType WRITE setOrderType NOTIFY orderTypeChanged)
    Q_PROPERTY(int orderNumber READ orderNumber WRITE setOrderNumber  NOTIFY orderNumberChanged)
    Q_PROPERTY(float discount READ discount WRITE setDiscount NOTIFY discountChanged)
    Q_PROPERTY(float taxes READ taxes WRITE setTaxes NOTIFY taxesChanged)
    Q_PROPERTY(QString coupon READ coupon WRITE setCoupon NOTIFY couponChanged)
    Q_PROPERTY(QString couponStatus READ couponStatus WRITE setCouponStatus NOTIFY couponStatusChanged)
public:
    explicit CurrentOrderList(QObject *parent = nullptr);
    QVector<OrderItem> items() const;


    float totalPrice() const;
    void setTotalPrice(float newTotalPrice);

    const QString &orderType() const;
    void setOrderType(const QString &newOrderType);

    int orderNumber() const;
    void setOrderNumber(int newOrderNumber);

    float discount() const;
    void setDiscount(float newDiscount);

    float taxes() const;
    void setTaxes(float newTaxes);

    QString coupon() const;
    void setCoupon(const QString &newCoupon);

    QString couponStatus() const;
    void setCouponStatus(const QString &newCouponStatus);

signals:
    void preCategoryChanged();
    void postCategoryChanged();

    void preItemAppended();
    void postItemAppended();

    void preItemRemoved(int index);
    void postItemRemoved();

    void totalPriceChanged();
    void orderTypeChanged();

    void orderNumberChanged();

    void orderInserted(Order order);
    void orderUpdated(int index, Order &order);

    void discountChanged();

    void taxesChanged();

    void couponChanged();

    void couponStatusChanged();



public slots:
    void appendItem(QVariantMap item);
    void loadOrder(int orderId);
    void insertOrder();
    void updateOrder(int index);
    void createNewOrder();
    void cancelCurrentOrder();
    void removeItemAt(int index);
    bool setItemAt(int index, const OrderItem &item);
    void applyActiveCoupon();


private:
    Order getCurrentOrder();
    void nextOrderId() ;
    bool insertOrderItems(int orderId);
    QVector<OrderItem> mItems;
    float m_totalPrice=0.0;
    QString m_orderType="dineIn";
    int m_orderNumber=1;
    float m_discount=0;
    int m_orderId;
    float m_taxes=0;
    Settings *settings = Settings::getInstance();
    QString m_coupon;
    QString m_couponStatus;
    Printer *printer = Printer::getInstance();

};

#endif // CURRENTORDERLIST_H
