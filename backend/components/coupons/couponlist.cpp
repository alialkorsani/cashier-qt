#include "couponlist.h"

CouponList::CouponList(QObject *parent)
    : QObject{parent}
{

}

QVector<CouponItem> CouponList::items() const
{
    return mItems;
}

bool CouponList::setItemAt(int index, CouponItem &item)
{

}

void CouponList::appendItem(QVariantMap item)
{

}

void CouponList::removeItem(int index)
{

}
