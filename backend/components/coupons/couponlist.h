#ifndef COUPONLIST_H
#define COUPONLIST_H

#include <QObject>
#include <QVariantMap>
#include <QSqlQuery>
#include <QSqlError>
#include "./Coupon.h"
#include <QDebug>
#include <QMap>
#include <QDateTime>
#include <QDate>
#include "../settings/settings.h"
class CouponList : public QObject
{
    Q_OBJECT
public:
    explicit CouponList(QObject *parent = nullptr);
    QVector<CouponItem> items() const ;
    bool setItemAt(int index,CouponItem &item);

    static CouponItem getCoupon(QString code);
    static QString status(CouponItem coupon);
signals:
    void preItemAppended();
    void postItemAppended();

    void preItemRemoved(int index);
    void postItemRemoved();

    void dataChanged(int index);

public slots:
    void appendItem(QVariantMap item);
    void removeItem(int index);
    void setActiveCoupon( QString code);

private:

    QVector<CouponItem> mItems;
    Settings *settings = Settings::getInstance();

};

#endif // COUPONLIST_H
