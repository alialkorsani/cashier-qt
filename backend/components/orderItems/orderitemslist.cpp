#include "orderitemslist.h"

OrderItemsList::OrderItemsList(QObject *parent)
    : QObject{parent}
{

}

QVector<OrderItem> OrderItemsList::items() const
{
return mItems;
}

int OrderItemsList::orderId() const
{
    return m_orderId;
}

void OrderItemsList::setOrderId(int newOrderId)
{

    mItems.clear();
    m_orderId = newOrderId;
    emit orderIdChanged();

    emit preOrderChanged();
    QSqlQuery query;
    query.prepare("SELECT * FROM order_items WHERE orderId=:orderId");
         query.bindValue(":orderId", newOrderId);
    if(query.exec()){

        while(query.next()){

            int id= query.value( 0 ).toInt();
              QString name =query.value( 1 ).toString();
               int itemId=query.value( 2 ).toInt();
            int categoryId=query.value( 3 ).toInt();
             int count=query.value( 4 ).toInt();
             QString notes =query.value( 5 ).toString();
            float price=query.value( 6 ).toFloat();
             int discount=query.value( 7 ).toInt();

            mItems.append({id,name,itemId,categoryId,count,notes,price,discount});


        }

        emit postOrderChanged();
    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }


}

