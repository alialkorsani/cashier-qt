#include "currentorderlist.h"

CurrentOrderList::CurrentOrderList(QObject *parent)
    : QObject{parent}
{

}

QVector<OrderItem> CurrentOrderList::items() const
{
    return mItems;
}

bool CurrentOrderList::setItemAt(int index, const OrderItem &item)
{
if(index==0||index>=mItems.size()){

    return false;
}
const OrderItem &oldItem=mItems.at(index);
if(oldItem.id==item.id
      &&  oldItem.name==item.name
        &&  oldItem.itemId==item.itemId
         &&  oldItem.categoryName==item.categoryName
         &&  oldItem.categoryId==item.categoryId
         &&  oldItem.count==item.count
         &&  oldItem.notes==item.notes
         &&  oldItem.price==item.price
         &&  oldItem.discount==item.discount

        ){

    return false;
}
mItems[index]=item;
return true;
}

void CurrentOrderList::appendItem(QVariantMap item)
{
emit preItemAppended();
    OrderItem newItem={
         item["id"].toString(),
         item["name"].toString(),
         item["itemId"].toString(),
         item["categoryName"].toString(),
         item["categoryId"].toString(),
         item["count"].toInt(),
         item["notes"].toStringList(),
         item["price"].toInt(),
         item["discount"].toInt(),
        };
        mItems.append(newItem);
        emit postItemAppended();
}

void CurrentOrderList::removeCompletedItem()
{

}
