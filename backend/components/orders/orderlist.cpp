#include "orderlist.h"

OrderList::OrderList(QObject *parent)
    : QObject{parent}
{
    QTime currentTime=QTime::currentTime();
    QTime startHour=QTime::fromString("03:00");

    QDateTime today = QDateTime::currentDateTime();

     today.setTime(startHour);



        QDateTime tomorrow=QDateTime::currentDateTime();
         tomorrow.setTime(startHour);

         if(currentTime<startHour){

             today=today.addDays(-1);

         }else {
             tomorrow=tomorrow.addDays(1);
         }
         QString fromDate=today.toString("yyyy-M-dd HH:mm");
         QString toDate=tomorrow.toString("yyyy-M-dd HH:mm");
   qInfo()<<"fromDate:"<<fromDate;
    qInfo()<<"toDate:"<<toDate;
    m_filterData.insert("fromDate",fromDate);
    m_filterData.insert("toDate",toDate);

    QSqlQuery query;
    query.prepare("SELECT * FROM orders WHERE date BETWEEN :fromDate AND :toDate ORDER BY id DESC");
    query.bindValue(":fromDate",m_filterData.value("fromDate"));
    query.bindValue(":toDate", m_filterData.value("toDate"));

    if(query.exec()){

        while(query.next()){
            int id= query.value( 0 ).toInt();
            float totalPrice =query.value( 1 ).toFloat();
            QString date=query.value( 2 ).toString();
            int orderNumber=query.value( 3 ).toInt();
            float discount=query.value( 4 ).toFloat();
            QString orderType=query.value( 5 ).toString();
            mItems.append({id,totalPrice,date,orderNumber,discount,orderType});

        }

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

mItems[index]=item;
emit dataChanged();
return true;
}

void OrderList::appendItem(Order order)
{
  emit  preItemAppended();
    mItems.insert(0,order);

    emit postItemAppended();
}


void OrderList::removeCompletedItem()
{

}



const QVariantMap &OrderList::filterData() const
{
    return m_filterData;
}

void OrderList::setFilterData(const QVariantMap &newFilterData)
{
    m_filterData = newFilterData;
}
