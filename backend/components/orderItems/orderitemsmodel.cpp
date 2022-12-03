#include "orderitemsmodel.h"
#include "orderitemslist.h"

OrderItemsModel::OrderItemsModel(QObject *parent)
    : QAbstractListModel(parent)
    ,mList(nullptr)
{
}

int OrderItemsModel::rowCount(const QModelIndex &parent) const
{
    // For list models only the root node (an invalid parent) should return the list's size. For all
    // other (valid) parents, rowCount() should return 0 so that it does not become a tree model.
    if (parent.isValid()|| !mList)
        return 0;

    // FIXME: Implement me!
    return mList->items().size();
}

QVariant OrderItemsModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || !mList)
        return QVariant();

  const OrderItem item =mList->items().at(index.row());
    switch (role) {
    case id:
        return QVariant(item.id);
    case name:
        return QVariant(item.name);
    case itemId:
        return QVariant(item.itemId);
    case categoryId:
        return QVariant(item.categoryId);
    case count:
        return QVariant(item.count);
    case notes:
        return QVariant(item.notes);
    case price:
        return QVariant(item.price);
    case orderId:
        return QVariant(item.orderId);
    case discount:
        return QVariant(item.discount);


    }
    return QVariant();
}

bool OrderItemsModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (data(index, role) != value) {
        // FIXME: Implement me!
        emit dataChanged(index, index, {role});
        return true;
    }
    return false;
}

Qt::ItemFlags OrderItemsModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable; // FIXME: Implement me!
}

QHash<int, QByteArray> OrderItemsModel::roleNames() const
{
QHash<int,QByteArray> names;


names[id]="id";
names[name]="name";
names[itemId]="itemId";
names[categoryId]="categoryId";
names[count]="count";
names[notes]="notes";
names[price]="price";
names[orderId]="orderId";
names[discount]="discount";
return names;
}

OrderItemsList *OrderItemsModel::list() const
{
    return mList;
}

void OrderItemsModel::setList(OrderItemsList *list)
{
    beginResetModel();
    if(mList)
    {
        mList->disconnect(this);
    }


 mList=list;


if(mList){

    connect(mList,&OrderItemsList::preOrderChanged,this,[=](){
         beginResetModel();
         qInfo()<<"list size: "<<list->items().size();
                 mList=list;

    });
    connect(mList,&OrderItemsList::postOrderChanged,this,[=](){

    endResetModel();

    });
//    connect(mList,&ItemList::preItemAppended,this,[=](){
//        const int index=mList->items().size();
//        beginInsertRows(QModelIndex(),index,index);
//    });

//    connect(mList,&ItemList::postItemAppended,this,[=](){
//           endInsertRows();

//            });
//    connect(mList,&ItemList::dataChanged,this,[=](int index){
//        QModelIndex topLeft = createIndex(0,0);
//        QModelIndex bottomRight = createIndex( rowCount() ,0);
//        emit dataChanged( topLeft, bottomRight );
//            });

//    connect(mList,&ItemList::preItemRemoved,this,[=](int index){
//            beginRemoveRows(QModelIndex(),index,index);
//            });
//    connect(mList,&ItemList::postItemRemoved,this,[=](){
//            endRemoveRows();
//            });
}
endResetModel();
}
