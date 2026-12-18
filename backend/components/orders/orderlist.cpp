#include "orderlist.h"

OrderList::OrderList(QObject *parent)
    : QObject{parent}
{


    QString today = QDateTime::currentDateTime().toString("yyyy-MM-dd");




         QVariantMap filters;
         filters.insert("fromDate",today);
         filters.insert("toDate",today);
         filters.insert("orderType","all");
         filters.insert("dateLable","Today");
         filters.insert("orderTypeLable","All");

         setFilterData(filters);


}

QVector<Order> OrderList::items() const
{
    return mItems;
}

bool OrderList::setItemAt(int index, Order &item)
{
    const Order &order=mItems.at(index);

  qInfo()<<"item:"<<item.totalPrice;
  qInfo()<<"order:"<<order.totalPrice;



  if(order.status=="served"){
     m_totalIncome-=order.totalPrice;
      m_totalTaxes-=order.taxes;
  }
m_totalIncome+=item.totalPrice;
m_totalTaxes+=item.taxes;
mItems[index]=item;
emit totalIncomeChanged();
emit totalTaxesChanged();
emit dataChanged();

return true;
}

void OrderList::cancelOrder(int index)
{

 const Order &order=mItems.at(index);
 if(order.status=="canceled"){
  return;
 }
    QString queryString="UPDATE orders SET "
                  "status=:status"
                  " WHERE id=:id";
    QSqlQuery query ;
    query.prepare(queryString);

    query.bindValue(":status","canceled");
    query.bindValue(":id", order.id);
    if(!query.exec()){
              qDebug()<<"update error" << query.lastError().text();
              return;
      }

    m_totalIncome-=order.totalPrice;
    m_totalTaxes-=order.taxes;

    mItems[index].status="canceled";
    emit dataChanged();
    emit totalIncomeChanged();
    emit totalTaxesChanged();

}

void OrderList::removeItemAt(int index)
{
    const Order &Item=mItems.at(index);
     emit preItemRemoved(index);

     mItems.removeAt(index);

     emit postItemRemoved();
}

void OrderList::appendItem(Order order)
{

    QDateTime currentDateTime  = QDateTime::currentDateTime();

    QDateTime tomorrow=QDateTime::fromString(m_filterData.value("toDate").toString(), "yyyy-MM-dd");
    QTime currentTime=QTime::currentTime();
    QTime startHour=QTime::fromString(settings->dayEndsAt());

         tomorrow.setTime(startHour);
         if(currentTime>startHour && (m_filterData.value("orderType").toString()=="all"|| order.orderType==m_filterData.value("orderType").toString())){
             tomorrow=tomorrow.addDays(1);
         }
         if(currentDateTime<tomorrow){

               emit  preItemAppended();
               mItems.insert(0,order);

               emit postItemAppended();


               m_totalIncome+=order.totalPrice;
               m_totalTaxes+=order.taxes;
               emit totalIncomeChanged();
               emit totalTaxesChanged();


         }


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
    m_totalIncome=0;
    m_totalTaxes=0;
    for(int i=0;i<mItems.size(); ){
        removeItemAt(i);
    }
    QDateTime today=QDateTime::fromString(newFilterData.value("fromDate").toString(), "yyyy-MM-dd");
    QDateTime tomorrow=QDateTime::fromString(newFilterData.value("toDate").toString(), "yyyy-MM-dd");
    QTime currentTime=QTime::currentTime();
    QTime startHour=QTime::fromString(settings->dayEndsAt());
         today.setTime(startHour);
         tomorrow.setTime(startHour);

         if(currentTime<startHour){
             today=today.addDays(-1);
         }else {
             tomorrow=tomorrow.addDays(1);
         }
         m_filterData = newFilterData;
         QString fromDate=today.toString("yyyy-MM-dd HH:mm");
         QString toDate=tomorrow.toString("yyyy-MM-dd HH:mm");
         QString orderType =m_filterData.value("orderType").toString();
        qInfo()<<"orderType:"<<orderType;
        qInfo()<<"toDate:"<<toDate;
        qInfo()<<"fromDate:"<<fromDate;


    QSqlQuery query;
    QString orderTypeFilter="";
    if(orderType=="all"){
      orderTypeFilter="orderType IS NOT NULL";
    }else {
       orderTypeFilter="orderType=:orderType";
    }
    query.prepare("SELECT * FROM orders WHERE (date BETWEEN :fromDate AND :toDate) AND "+orderTypeFilter+
                  " ORDER BY id DESC");
    query.bindValue(":fromDate",fromDate);
    query.bindValue(":toDate", toDate);
    if(orderType!="all"){
        query.bindValue(":orderType", orderType);
    }


    if(query.exec()){

        while(query.next()){
            int id= query.value( 0 ).toInt();
            float totalPrice =query.value( 1 ).toFloat();
            QString date=query.value( 2 ).toString();
            int orderNumber=query.value( 3 ).toInt();
            float discount=query.value( 4 ).toFloat();
            QString orderType=query.value( 5 ).toString();
             float taxes=query.value( 6 ).toFloat();
              QString status=query.value( 7 ).toString();
                QString coupon=query.value( 8 ).toString();
            emit preItemAppended();
            mItems.append({id,totalPrice,date,orderNumber,discount,orderType,taxes,status,coupon});
            emit postItemAppended();
            if(status=="served"){
                // totalPrice already has the discount taken off.
                m_totalIncome+=totalPrice;
                m_totalTaxes+=taxes;
            }

        }
        emit totalIncomeChanged();
        emit totalTaxesChanged();
        emit filterDataChanged();
      }else {
        qInfo()<<"query error"<<query.lastError().text();
      }

}

float OrderList::totalIncome() const
{
    return m_totalIncome;
}

void OrderList::setTotalIncome(float newTotalIncome)
{
    if (qFuzzyCompare(m_totalIncome, newTotalIncome))
        return;
    m_totalIncome = newTotalIncome;
    emit totalIncomeChanged();
}

float OrderList::totalTaxes() const
{
    return m_totalTaxes;
}

void OrderList::setTotalTaxes(float newTotalTaxes)
{
    if (qFuzzyCompare(m_totalTaxes, newTotalTaxes))
        return;
    m_totalTaxes = newTotalTaxes;
    emit totalTaxesChanged();
}
