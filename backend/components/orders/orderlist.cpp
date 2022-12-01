#include "orderlist.h"

OrderList::OrderList(QObject *parent)
    : QObject{parent}
{

    QSqlQuery query;
    if(query.exec("SELECT * FROM orders ORDER BY id DESC")){

        while(query.next()){
            int id= query.value( 0 ).toInt();
            float totalPrice =query.value( 1 ).toFloat();
            QString date=query.value( 2 ).toString();
            int orderNumber=query.value( 3 ).toInt();
            float discount=query.value( 4 ).toFloat();
             QString orderType=query.value( 5 ).toString();
        qInfo()<<"totalPrice:"<<totalPrice;

            mItems.append({id,totalPrice,date,orderNumber,discount,orderType});

        }
        qInfo()<<"finished :" <<mItems.length();
       // emit categoriesChanged();
      }else {
        qInfo()<<"query error"<<query.lastError().text();
      }


}

QVector<Order> OrderList::items() const
{
    return mItems;
}

bool OrderList::setItemAt(int index, Order &item)
{
if(index==0||index>=mItems.size()){

    return false;
}



const Order &oldItem=mItems.at(index);
if(oldItem.id==item.id
      &&  oldItem.totalPrice==item.totalPrice
        &&  oldItem.date==item.date
         &&  oldItem.orderNumber==item.orderNumber
          &&  oldItem.discount==item.discount
           &&  oldItem.orderType==item.orderType

        ){

    return false;
}
mItems[index]=item;
return true;
}

void OrderList::appendItem(Order order)
{
  emit  preItemAppended();
    mItems.append(order);
    std::reverse(mItems.begin(), mItems.end());

   emit postItemAppended();
}
void OrderList::removeCompletedItem()
{

}


