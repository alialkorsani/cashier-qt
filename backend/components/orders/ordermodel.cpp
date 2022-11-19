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

    // FIXME: Implement me!
    switch (role) {
    case id:
        return QVariant(id);
    case name:
        return  QVariant(name);
    case itemId:
        return  QVariant(itemId);
    case categoryName:
        return  QVariant(categoryName);
    case categoryId:
        return  QVariant(categoryId);
    case count:
        return  QVariant(count);
    case notes:
        return  QVariant(notes);
    case price:
        return  QVariant(price);
    case discount:
        return  QVariant(discount);


    }
    return QVariant();
}

bool OrderModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if(!mList)
        return false;

     OrderItem item =mList->items().at(index.row());
    switch (role) {
    case id:
         item.id=value.toString();
        break;

    case name:
        item.name=  value.toString();
    case itemId:
        item.itemId=  value.toString();
    case categoryName:
        item.categoryName=  value.toString();
    case categoryId:
        item.categoryId=  value.toString();
    case count:
        item.count=  value.toInt();
    case notes:
        item.notes=  value.toString();
    case price:
         item.price=  value.toInt();
    case discount:
        item.discount=  value.toInt();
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
names[name]="id";
names[itemId]="itemId";
names[categoryName]="categoryName";
names[categoryId]="categoryId";
names[count]="count";
names[notes]="notes";
names[price]="price";
names[discount]="discount";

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
    connect(mList,&OrderList::preItemRemoved,this,[=](int index){
            beginRemoveRows(QModelIndex(),index,index);
            });
    connect(mList,&OrderList::postItemRemoved,this,[=](){
            endRemoveRows();
            });
}
endResetModel();
}

