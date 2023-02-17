#ifndef COUPON_H
#define COUPON_H
#include <QObject>

struct CouponItem
{
    int id;
    QString code;
    int off=0;
    QString fromDate;
    QString toDate;
    bool enabled;
    QString title;

};
#endif // COUPON_H
