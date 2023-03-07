#include "currentorderlist.h"


CurrentOrderList::CurrentOrderList(QObject *parent)
    : QObject{parent}
{
nextOrderId();
applyActiveCoupon();
}

void CurrentOrderList::nextOrderId()
{
    QSqlQuery query ;

    if(query.exec("SELECT * FROM orders WHERE id= (SELECT MAX(id) FROM orders)")){
         m_orderNumber=1;
        while(query.next()){

        QTime currentTime=QTime::currentTime();
        QTime startHour=QTime::fromString(settings->dayEndsAt());
        QDateTime dayBeginning  = QDateTime::currentDateTime();

         dayBeginning.setTime(startHour);
        if(currentTime<startHour){
            dayBeginning=dayBeginning.addDays(-1);
        }
 QDateTime lastOrderDate=QDateTime::fromString(query.value( 2 ).toString(), "yyyy-M-dd HH:mm");
        long seconds =dayBeginning.secsTo(lastOrderDate);
         int hours = (int)((seconds / (60 * 60)) % 24);


  if(seconds<0 ){

      //reset order number counter
    qInfo()<<"order number counter";
      m_orderNumber=1;

  }else {
       //increase order number counter
      m_orderNumber= query.value( 3 ).toInt()+1;
qInfo()<<"increase order number counter:"<<query.value( 3 ).toInt()+1;



  }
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

if(oldItem.id==item.id
      &&  oldItem.name==item.name
        &&  oldItem.itemId==item.itemId
         &&  oldItem.categoryId==item.categoryId
         &&  oldItem.count==item.count
         &&  oldItem.notes==item.notes
         &&  oldItem.price==item.price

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

Order CurrentOrderList::getCurrentOrder()
{
    float taxes=m_totalPrice*(m_taxes/100);
    float discount=m_totalPrice*(m_discount/100);
    QDateTime currentDate = QDateTime::currentDateTime();
    QString date=currentDate.toString("yyyy-M-dd HH:mm");
    Order order;
    order.orderNumber=m_orderNumber;
    order.orderType=m_orderType;
    order.date=date;
    order.totalPrice=m_totalPrice-discount;
    order.discount=discount;
    order.taxes=taxes;
    order.status="served";
    order.coupon=m_coupon;
    order.subtotalPrice=m_totalPrice;

    return order;
}




bool CurrentOrderList::insertOrderItems(int orderId)
{
    qInfo()<<"m_orderId:"<<orderId;
    QSqlQuery query ;
       query.prepare("INSERT INTO order_items "
                     "(name,itemId,categoryId,count,notes,price,discount,orderId) VALUES "
                     "(:name,:itemId,:categoryId,:count,:notes,:price,:discount,:orderId)");

       for(int i=0;i<mItems.size();i++){

           OrderItem item=mItems.at(i);
              qInfo()<<"item.notes:"<<item.notes;
           query.bindValue(":name", item.name);
           query.bindValue(":itemId", item.itemId);
           query.bindValue(":categoryId", item.categoryId);
           query.bindValue(":count", item.count);
           query.bindValue(":notes", item.notes);
           query.bindValue(":price", item.price);
           query.bindValue(":discount", item.discount);
           query.bindValue(":orderId", orderId);
            query.bindValue(":orderId", orderId);


                 if(!query.exec()){
                           qDebug() <<"insert items error :" <<query.lastError().text();
                           return false;
                       }

                }
       return true;
}

void CurrentOrderList::applyActiveCoupon()
{
    CouponItem coupon=CouponList::getCoupon(settings->activeCoupon());
    setCoupon(coupon.code);
}





void CurrentOrderList::appendItem(QVariantMap item)
{

    QString val= Settings::getInstance()->dayEndsAt();
qInfo()<<"xxxxxxx"<<val;
for(int i=0;i< mItems.size();i++){
    if(mItems.at(i).itemId==item["itemId"].toInt()){
       return;
    }
}


emit preItemAppended();
    OrderItem newItem={
         item["id"].toInt(),
         item["name"].toString(),
         item["itemId"].toInt(),
         item["categoryId"].toInt(),
         item["count"].toInt(),
         item["notes"].toString(),
         item["price"].toFloat(),
        };
        mItems.append(newItem);
        setTotalPrice(m_totalPrice + item["price"].toFloat()* item["count"].toInt());
        emit postItemAppended();
}

void CurrentOrderList::loadOrder(int orderId)
{
 QSqlQuery query ;
cancelCurrentOrder();
 m_orderId=orderId;
 query.prepare("SELECT * FROM order_items WHERE orderId=:id");
 query.bindValue(":id",orderId);
 if(!query.exec()){
           qDebug() << query.lastError().text();
           return;
       }

 while (query.next()) {
 QVariantMap item ;
 item.insert("id",query.value( 0 ));
 item.insert("name",query.value( 1 ));
 item.insert("itemId",query.value( 2 ));
   item.insert("categoryId",query.value( 3 ));
    item.insert("count",query.value( 4 ));
     item.insert("notes",query.value( 5 ));
      item.insert("price",query.value( 6 ));
       item.insert("orderId",query.value( 7 ));
        item.insert("discount",query.value( 8 ));

        appendItem(item);
 }


}

void CurrentOrderList::insertOrder()
{

QSqlQuery orderQuery ;
QString queryString= "INSERT INTO orders "
                     "(totalPrice,date,orderNumber,discount,orderType,taxes,status,coupon,subtotalPrice)"
                     " VALUES (:totalPrice,:date,:orderNumber,:discount,:orderType,:taxes,:status,:coupon,:subtotalPrice)";


Order order=getCurrentOrder();

  orderQuery.prepare(queryString);
  orderQuery.bindValue(":totalPrice", order.totalPrice);
  orderQuery.bindValue(":date", order.date);
  orderQuery.bindValue(":orderNumber", order.orderNumber);
  orderQuery.bindValue(":orderType",order.orderType);
  orderQuery.bindValue(":discount",order.discount);
  orderQuery.bindValue(":taxes",order.taxes);
   orderQuery.bindValue(":status",order.status);
   orderQuery.bindValue(":coupon",order.coupon);
   orderQuery.bindValue(":subtotalPrice",order.subtotalPrice);

  if(!orderQuery.exec()){
            qDebug()<<"update error" << orderQuery.lastError().text();
            return;
   }



  int orderId= orderQuery.lastInsertId().toInt();
  order.id=orderId;


  if(insertOrderItems(order.id)){
      createNewOrder();
  }

  emit orderInserted(order);



  QPrinter printer;
 QString temp= QDir::tempPath();

  qDebug()<<"temp "<<temp;
  printer.setOutputFileName(temp+"/bill.pdf");
  printer.setPageSize(QPageSize::A4);
  printer.setFullPage(true);
  printer.setPageMargins(QMarginsF(0, 0, 0, 0));

  // Create a text document and set the text
  QTextDocument document;

 QString html = QString(
             "<html><head></head><body><center><img src=':/resources/images/placeholderImage.png' /> </center> <center> <p>%1</p> </center> <center> <div style='padding: 20px; border: 2px dotted gray; border-radius: 10px'>#%2</div> </center> <table cellpadding='0' cellspacing='0' width='100%'> <tr> <td style='color: gray; padding-top: 10px'>Order Type</td> <td style='text-align: right; padding-top: 10px'>Din in</td> </tr> <tr> <td style='color: gray; padding-top: 10px'>Order Number</td> <td style='text-align: right; padding-top: 10px'>10</td> </tr> <tr> <td colspan='2' style='padding-top: 10px'> <hr /> </td> </tr> <tr> <td style='color: gray; padding-top: 10px'>order1</td> <td style='text-align: right; padding-top: 10px'>10</td> </tr> <tr> <td style='color: gray; padding-top: 10px'>order1</td> <td style='text-align: right; padding-top: 10px'>10</td> </tr> <tr> <td colspan='2' style='padding-top: 10px'> <hr /> </td> </tr> <tr> <td style='color: gray; padding-top: 10px'>Items</td> <td style='text-align: right; padding-top: 10px'>3</td> </tr> <tr> <td style='color: gray; padding-top: 10px'>Discount</td> <td style='text-align: right; padding-top: 10px'>0</td> </tr> <tr> <td style='color: gray; padding-top: 10px'>Total</td> <td style='text-align: right; padding-top: 10px'>20</td> </tr> </table> </body></html>"
                       ).arg(order.date).arg(order.id);

  document.setHtml(html);


  // Print the document
  document.print(&printer);


}

void CurrentOrderList::updateOrder(int index)
{

    QString queryString="UPDATE orders SET "
                  "totalPrice=:totalPrice,"
                  "date=:date,"
                  "orderNumber=:orderNumber,"
                  "discount=:discount,"
                  "orderType=:orderType,"
                  "taxes=:taxes,"
                  "status=:status,"
                  "subtotalPrice=:subtotalPrice,"
                   "coupon=:coupon"
                  " WHERE id=:id";
    QSqlQuery query ;
    query.prepare(queryString);

    Order order=getCurrentOrder();
    order.id=m_orderId;
    query.bindValue(":totalPrice", order.totalPrice);
    query.bindValue(":date", order.date);
    query.bindValue(":orderNumber", order.orderNumber);
    query.bindValue(":orderType",order.orderType);
    query.bindValue(":discount",order.discount);
     query.bindValue(":taxes",order.taxes);
     query.bindValue(":status",order.status);
      query.bindValue(":coupon",order.coupon);
       query.bindValue(":subtotalPrice", order.subtotalPrice);
    query.bindValue(":id", order.id);
    if(!query.exec()){
              qDebug()<<"update error" << query.lastError().text();
              return;
      }




     query.prepare("DELETE FROM order_items WHERE orderId=:orderId");
      query.bindValue(":orderId", order.id);
     if(!query.exec()){
            qDebug() <<"delete error"<< query.lastError().text();
     return;
     }

     insertOrderItems(order.id);

     emit orderUpdated(index,order);

}

void CurrentOrderList::createNewOrder()
{

    for(int i=0;i<mItems.size(); ){
        removeItemAt(i);

    }
 setOrderNumber(m_orderNumber+1);
  applyActiveCoupon();
}

void CurrentOrderList::cancelCurrentOrder()
{
    nextOrderId();

    for(int i=0;i<mItems.size(); ){
        removeItemAt(i);
    }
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

float CurrentOrderList::discount() const
{
    return m_discount;
}

void CurrentOrderList::setDiscount(float newDiscount)
{
    if (qFuzzyCompare(m_discount, newDiscount))
        return;
    m_discount = newDiscount;
    emit discountChanged();
}

float CurrentOrderList::taxes() const
{
    return m_taxes;
}

void CurrentOrderList::setTaxes(float newTaxes)
{
    if (qFuzzyCompare(m_taxes, newTaxes))
        return;
    m_taxes = newTaxes;
    emit taxesChanged();
}

QString CurrentOrderList::coupon() const
{
    return m_coupon;
}

void CurrentOrderList::setCoupon(const QString &newCoupon)
{
qInfo()<<"m_coupon:"<<m_coupon;
qInfo()<<"newCoupon:"<<newCoupon;

    if (m_coupon == newCoupon)
        return;

    m_coupon = newCoupon;
    CouponItem coupon=CouponList::getCoupon(newCoupon);
   QString status= CouponList::status(coupon);


  if(status =="active"){
    setDiscount(coupon.off);
    setCouponStatus("valid");
  }
   setCouponStatus(status);



    emit couponChanged();
}

QString CurrentOrderList::couponStatus() const
{
    return m_couponStatus;
}

void CurrentOrderList::setCouponStatus(const QString &newCouponStatus)
{
    if (m_couponStatus == newCouponStatus)
        return;
    m_couponStatus = newCouponStatus;
    emit couponStatusChanged();
}
