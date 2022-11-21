#include "currentorderlist.h"

CurrentOrderList::CurrentOrderList(QObject *parent)
    : QObject{parent}
{
  QSqlQuery query ;

  if(query.exec("SELECT * FROM orders ORDER BY orderNumber DESC LIMIT 1")){
      while(query.next()){
        //QString date =query.value( 2 ).toString();
        m_orderNumber= query.value( 3 ).toInt()+1;


      }

  }else {
      qInfo()<<"query error"<<query.lastError().text();
  }


}

QVector<OrderItem> CurrentOrderList::items() const
{
    return mItems;
}

bool CurrentOrderList::setItemAt(int index, const OrderItem &item)
{

//if(index==0||index>=mItems.size()){

//    return false;
//}
const OrderItem &oldItem=mItems.at(index);

 qInfo()<<"oldItem"<<oldItem.count;
  qInfo()<<"item"<<item.count;
if(oldItem.id==item.id
      &&  oldItem.name==item.name
        &&  oldItem.itemId==item.itemId
         &&  oldItem.categoryId==item.categoryId
         &&  oldItem.count==item.count
         &&  oldItem.notes==item.notes
         &&  oldItem.price==item.price
         &&  oldItem.discount==item.discount
){

    return false;
}
if(item.count >oldItem.count){
     setTotalPrice(m_totalPrice+item.price);
}else if(item.count < oldItem.count) {
    setTotalPrice(m_totalPrice-item.price);
}

mItems[index]=item;

return true;
}



void CurrentOrderList::appendItem(QVariantMap item)
{


for(int i=0;i< mItems.size();i++){
    if(mItems.at(i).id==item["id"].toString()){
       return;
    }
}


emit preItemAppended();
    OrderItem newItem={
         item["id"].toString(),
         item["name"].toString(),
         item["itemId"].toString(),
         item["categoryId"].toString(),
         item["count"].toInt(),
         item["notes"].toString(),
         item["price"].toInt(),
         item["discount"].toInt(),
        };
        mItems.append(newItem);
        setTotalPrice(m_totalPrice + item["price"].toInt());
        emit postItemAppended();
}

void CurrentOrderList::submitOrder()
{

 QSqlQuery orderQuery ;
QDateTime date = QDateTime::currentDateTime();
  orderQuery.prepare("INSERT INTO orders (totalPrice,date,orderNumber,orderType) VALUES (:totalPrice,:date,:orderNumber,:orderType)");
  orderQuery.bindValue(":totalPrice", m_totalPrice);
  orderQuery.bindValue(":date", date.toString("yyyy-MM-dd HH:mm"));
  orderQuery.bindValue(":orderNumber", m_orderNumber);
    orderQuery.bindValue(":orderType",m_orderType);
  if(!orderQuery.exec()){
            qDebug() << orderQuery.lastError().text();
            return;
        }

int orderId= orderQuery.lastInsertId().toInt();
 QSqlQuery query ;

    query.prepare("INSERT INTO order_items (name,itemId,categoryId,count,notes,price,discount,orderId) VALUES (:name,:itemId,:categoryId,:count,:notes,:price,:discount,:orderId)");


    for(int i=0;i<mItems.size();i++){
        OrderItem item=mItems.at(i);
        query.bindValue(":name", item.name);
        query.bindValue(":itemId", item.itemId);
        query.bindValue(":categoryId", item.categoryId);
        query.bindValue(":count", item.count);
        query.bindValue(":notes", item.notes);
        query.bindValue(":price", item.price);
        query.bindValue(":discount", item.discount);
        query.bindValue(":orderId", orderId);
              if(!query.exec()){
                        qDebug() << query.lastError().text();
                    }

             }

    createNewOrder();




}

void CurrentOrderList::createNewOrder()
{


    for(int i=0;i<mItems.size(); ){
        removeItemAt(i);

    }
 setOrderNumber(m_orderNumber+1);

}

void CurrentOrderList::removeItemAt(int index)
{
       const OrderItem &Item=mItems.at(index);
        emit preItemRemoved(index);
        setTotalPrice(m_totalPrice-(Item.price*Item.count));
        mItems.removeAt(index);

        emit postItemRemoved();
}

float CurrentOrderList::totalPrice() const
{
    return m_totalPrice;
}

void CurrentOrderList::setTotalPrice(float newTotalPrice)
{
    if (qFuzzyCompare(m_totalPrice, newTotalPrice))
        return;
    m_totalPrice = newTotalPrice;
    emit totalPriceChanged();
}

const QString &CurrentOrderList::orderType() const
{
    return m_orderType;
}

void CurrentOrderList::setOrderType(const QString &newOrderType)
{
    if (m_orderType == newOrderType)
        return;
    m_orderType = newOrderType;
    emit orderTypeChanged();
}

int CurrentOrderList::orderNumber() const
{
    return m_orderNumber;
}

void CurrentOrderList::setOrderNumber(int newOrderNumber)
{
    if (m_orderNumber == newOrderNumber)
        return;
    m_orderNumber = newOrderNumber;
    emit orderNumberChanged();
}
