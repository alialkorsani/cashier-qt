#include "ordermodel.h"
#include "orderlist.h"

OrderModel::OrderModel(QObject *parent)
    : QAbstractListModel(parent)
    ,mList(nullptr)
{


}

int OrderModel::rowCount(const QModelIndex &parent) const
{
    // For list models only the root node (an invalid parent) should return the list's size. For all
    // other (valid) parents, rowCount() should return 0 so that it does not become a tree model.
    if (parent.isValid() || !mList)
        return 0;

    // FIXME: Implement me!
    return mList->items().size();
}

QVariant OrderModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

 const Order item =mList->items().at(index.row());
    switch (role) {
    case id:
        return QVariant(item.id);
    case totalPrice:
        return  QVariant(item.totalPrice);
    case date:
        return  QVariant(item.date);
    case orderNumber:
        return  QVariant(item.orderNumber);
    case discount:
        return  QVariant(item.discount);
    case orderType:
        return  QVariant(item.orderType);
    case taxes:
        return  QVariant(item.taxes);
    case  status:
        return  QVariant(item.status);
    case  coupon:
        return  QVariant(item.coupon);

    }
    return QVariant();
}

bool OrderModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if(!mList)
        return false;

     Order item =mList->items().at(index.row());
    switch (role) {
    case id:
         item.id=value.toInt();
        break;
    case totalPrice:
        item.totalPrice=value.toFloat();
         break;
    case date:
        item.date=value.toString();
         break;
    case orderNumber:
        item.orderNumber=value.toInt();
         break;
    case discount:
        item.discount=value.toFloat();
         break;
    case orderType:
        item.orderType=value.toString();
         break;
    case taxes:
        item.taxes=value.toFloat();
         break;
    case status:
        item.status=value.toString();
         break;
    case coupon:
        item.coupon=value.toString();
         break;

    }
    if (mList->setItemAt(index.row(),item)) {
        // FIXME: Implement me!
        emit dataChanged(index, index, {role});
        return true;
    }
    return false;
}

Qt::ItemFlags OrderModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable; // FIXME: Implement me!
}

QHash<int, QByteArray> OrderModel::roleNames() const
{
QHash<int,QByteArray> names;
names[id]="id";
names[totalPrice]="totalPrice";
names[date]="date";
names[orderNumber]="orderNumber";
names[discount]="discount";
names[orderType]="orderType";
names[taxes]="taxes";
names[status]="status";
names[coupon]="coupon";


return names;
}

OrderList *OrderModel::list() const
{
    return mList;
}





void OrderModel::setList(OrderList *list)
{
    beginResetModel();
    if(mList)
    {
        mList->disconnect(this);
    }
    mList=list;
    if(mList){

        connect(mList,&OrderList::preItemAppended,this,[=](){
            const int index=mList->items().size();
            beginInsertRows(QModelIndex(),index,index);
        });

        connect(mList,&OrderList::postItemAppended,this,[=](){
               endInsertRows();

                });

        connect(mList,&OrderList::dataChanged,this,[=](){
            QModelIndex topLeft = createIndex(0,0);
            QModelIndex bottomRight = createIndex( rowCount() ,0);
            emit dataChanged( topLeft, bottomRight );
                });
    connect(mList,&OrderList::preItemRemoved,this,[=](int index){
            beginRemoveRows(QModelIndex(),index,index);
            });
    connect(mList,&OrderList::postItemRemoved,this,[=](){
            endRemoveRows();
            });
}
endResetModel();
}

