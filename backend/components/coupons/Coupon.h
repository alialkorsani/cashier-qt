#ifndef COUPON_H
#define COUPON_H
#include <QObject>

struct CouponItem
{
    int id;
    QString code;
    int off;
    QString fromDate;
    QString toDate;
    bool enabled;
    QString title;
};
#endif // COUPON_H
