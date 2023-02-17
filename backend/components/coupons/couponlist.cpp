#include "couponlist.h"

CouponList::CouponList(QObject *parent)
    : QObject{parent}
{



    QSqlQuery query;
    if(query.exec("SELECT * FROM coupons")){

        while(query.next()){
            int id= query.value( 0 ).toInt();
            QString code= query.value( 1 ).toString();
            int off= query.value( 2 ).toInt();
            QString fromDate= query.value( 3 ).toString();
            QString toDate= query.value( 4 ).toString();;
            bool enabled= query.value( 5 ).toBool();
            QString title= query.value( 6 ).toString();
            mItems.append({id,code,off,fromDate,toDate,enabled,title});

        }


    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }

}

QVector<CouponItem> CouponList::items() const
{
    return mItems;
}

bool CouponList::setItemAt(int index, CouponItem &item)
{

}

CouponItem CouponList::getCoupon(QString code)
{
     qInfo()<<"CouponItem CouponList::getCoupon"<<code;
         CouponItem coupon ;
    QSqlQuery query ;
    query.prepare("SELECT * FROM coupons WHERE code=:code");
    query.bindValue(":code",code);

    if(query.exec()){

        while (query.next()) {
            int id= query.value( 0 ).toInt();
            QString code= query.value( 1 ).toString();
            int off= query.value( 2 ).toInt();
            QString fromDate= query.value( 3 ).toString();
            QString toDate= query.value( 4 ).toString();;
            bool enabled= query.value( 5 ).toBool();
            QString title= query.value( 6 ).toString();

            coupon.id=id;
            coupon.code=code;
            coupon.off=off;
            coupon.fromDate=fromDate;
            coupon.toDate=toDate;
            coupon.enabled=enabled;
            coupon.title=title;
        }

        return coupon;

    }else {
        qInfo()<<"query error"<<query.lastError().text();

        return coupon;
    }
}

void CouponList::appendItem(QVariantMap item)
{

}

void CouponList::removeItem(int index)
{

}
