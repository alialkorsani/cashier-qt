#include "orderlist.h"

OrderList::OrderList(QObject *parent)
    : QObject{parent}
{

    QSqlQuery query;
    if(query.exec("SELECT * FROM orders")){

        while(query.next()){
            QString id= query.value( 0 ).toString();
            QString name =query.value( 1 ).toString();
            QString itemId=query.value( 2 ).toString();
            QString categoryName=query.value( 3 ).toString();
            QString categoryId=query.value( 4 ).toString();
            int count=query.value( 5 ).toInt();
            QString notes=query.value( 6 ).toString();
            int price=query.value( 7 ).toInt();
            int discount=query.value( 8 ).toInt();

            mItems.append({id,name,itemId,categoryName,categoryId,count,notes,price,discount});

        }
        qInfo()<<"finished :" <<mItems.length();
       // emit categoriesChanged();
    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }

}

QVector<OrderItem> OrderList::items() const
{
    return mItems;
}

bool OrderList::setItemAt(int index, OrderItem &item)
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

void OrderList::appendItem(OrderItem item)
{
qInfo()<<"append called";
}
void OrderList::removeCompletedItem()
{

}
