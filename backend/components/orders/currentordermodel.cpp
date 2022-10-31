#include "currentordermodel.h"
#include "currentorderlist.h"
CurrentOrderModel::CurrentOrderModel(QObject *parent)
    : QAbstractListModel(parent),
      mList(nullptr)
{
}

int CurrentOrderModel::rowCount(const QModelIndex &parent) const
{
    // For list models only the root node (an invalid parent) should return the list's size. For all
    // other (valid) parents, rowCount() should return 0 so that it does not become a tree model.
    if (parent.isValid()|| !mList)
        return 0;

    // FIXME: Implement me!
    return mList->items().size();
}

QVariant CurrentOrderModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    // FIXME: Implement me!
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
    case categoryName:
        return QVariant(item.categoryName);
    case categoryId:
        return QVariant(item.categoryId);
    case count:
        return QVariant(item.count);
    case notes:
        return QVariant(item.notes);
    case price:
        return QVariant(item.price);
    case discount:
        return QVariant(item.discount);

    }

    return QVariant();
}

bool CurrentOrderModel::setData(const QModelIndex &index, const QVariant &value, int role)
{

    if(!mList)
        return false;

     OrderItem item =mList->items().at(index.row());
    switch (role) {

    case id:
        item.id=value.toString();
       break;
    case name:
        item.name=value.toString();
       break;
    case itemId:
        item.itemId=value.toString();
       break;
    case categoryName:
        item.categoryName=value.toString();
       break;
    case categoryId:
        item.categoryId=value.toString();
       break;
    case count:
        item.count=value.toInt();
       break;
    case notes:
        item.notes=value.toStringList();
       break;
    case price:
        item.price=value.toInt();
       break;
    case discount:
        item.discount=value.toInt();
       break;




    }
    if (mList->setItemAt(index.row(),item)) {
        // FIXME: Implement me!
        emit dataChanged(index, index, {role});
        return true;
    }
    return false;
}

Qt::ItemFlags CurrentOrderModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable; // FIXME: Implement me!
}

QHash<int, QByteArray> CurrentOrderModel::roleNames() const
{
    QHash<int,QByteArray> names;
     names[id]="id";
    names[name]="name";
    names[itemId]="itemId";
    names[categoryName]="categoryName";
    names[categoryId]="categoryId";
    names[count]="count";
    names[notes]="notes";
    names[price]="price";
    names[discount]="discount";
    return names;
}

CurrentOrderList *CurrentOrderModel::list() const
{
    return mList;
}

void CurrentOrderModel::setList(CurrentOrderList *list)
{
    beginResetModel();
    if(mList)
    {
        mList->disconnect(this);
    }


 mList=list;


if(mList){

    connect(mList,&CurrentOrderList::preCategoryChanged,this,[=](){
         beginResetModel();
         qInfo()<<"list size: "<<list->items().size();
                 mList=list;

    });
    connect(mList,&CurrentOrderList::postCategoryChanged,this,[=](){

    endResetModel();

    });
    connect(mList,&CurrentOrderList::preItemAppended,this,[=](){
        const int index=mList->items().size();
        beginInsertRows(QModelIndex(),index,index);
    });

    connect(mList,&CurrentOrderList::postItemAppended,this,[=](){
           endInsertRows();

            });
    connect(mList,&CurrentOrderList::preItemRemoved,this,[=](int index){
            beginRemoveRows(QModelIndex(),index,index);
            });
    connect(mList,&CurrentOrderList::postItemRemoved,this,[=](){
            endRemoveRows();
            });
}
endResetModel();
}


