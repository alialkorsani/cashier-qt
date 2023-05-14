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

    const CouponItem &oldItem=mItems.at(index);
    if(
            oldItem.title==item.title
            &&  oldItem.code==item.code
            &&  oldItem.off==item.off
             &&  oldItem.fromDate==item.fromDate
            &&  oldItem.toDate==item.toDate
            ){

        return false;
    }

    mItems[index]=item;
    emit dataChanged(index);
    return true;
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

QString CouponList::status(CouponItem coupon)
{
qInfo()<<"coupon::"<<coupon.fromDate;
QDateTime now = QDateTime::currentDateTime();

QDateTime fromDate = QDateTime::fromString(coupon.fromDate, "yyyy-MM-dd");
QDateTime toDate = QDateTime::fromString(coupon.toDate, "yyyy-MM-dd");


QString result ="invalid";
 if(now>=fromDate && now<=toDate){
 result="active";
 }else if(now>toDate) {
      result="expired";
 }else if(fromDate>now) {
     result="pending";
 }


return result;
}

void CouponList::appendItem(QVariantMap item)
{


    QString title=item.value("title").toString();
    QString code=item.value("code").toString();
    int off= item.value("off").toInt();
    QString fromDate=item.value("fromDate").toString();
    QString toDate=item.value("toDate").toString();
    bool enabled=item.value("enabled").toBool();
    int id=item.value("id").toInt();
    int index=item.value("index").toInt();
    const bool isUpdate=item.value("isUpdate").toBool();
    qInfo()<<"isUpdate:"<<isUpdate;
    qInfo()<<"id:"<<id;
    if(!isUpdate){
        emit preItemAppended();
    }




    QSqlQuery query ;
    QString queryString;
    if(isUpdate){
        queryString="UPDATE coupons SET title=:title,code=:code,off=:off,fromDate=:fromDate,toDate=:toDate WHERE id=:id";
    }else {
        queryString="INSERT INTO coupons (title,code,off,fromDate,toDate) VALUES (:title,:code,:off,:fromDate,:toDate)";
    }
    query.prepare(queryString);
    query.bindValue(":title", title);
    query.bindValue(":code", code);
    query.bindValue(":off", off);
    query.bindValue(":fromDate", fromDate);
    query.bindValue(":toDate", toDate);
    if(isUpdate){
        query.bindValue(":id", id);
    }

    if(query.exec()){

        if(!isUpdate){
            id= query.lastInsertId().toInt();
        }

        CouponItem newItem={
            id,
            code,
            off,
            fromDate,
            toDate,
            enabled,
            title,
        };

        if(isUpdate){
            setItemAt(index,newItem);
//            if(newItem.code==settings->activeCoupon()){

//                settings->setActiveCoupon("");
//                  settings->setActiveCoupon(newItem.code);

//            }
            return;
        }

        mItems.append(newItem);
        emit postItemAppended();

    }else {
        qInfo()<<"category error name : " <<query.lastError().text();
    }

}

void CouponList::removeItem(int index)
{

}

void CouponList::setActiveCoupon(QString code)
{

}
