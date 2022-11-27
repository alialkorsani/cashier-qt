#include "itemmodel.h"
#include "itemlist.h"
ItemModel::ItemModel(QObject *parent)
    : QAbstractListModel(parent)
    ,mList(nullptr)
{
}

int ItemModel::rowCount(const QModelIndex &parent) const
{
    // For list models only the root node (an invalid parent) should return the list's size. For all
    // other (valid) parents, rowCount() should return 0 so that it does not become a tree model.
    if (parent.isValid()|| !mList)
        return 0;

    // FIXME: Implement me!
    return mList->items().size();
}

QVariant ItemModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || !mList)
        return QVariant();

    const Item item =mList->items().at(index.row());
    switch (role) {
    case id:
        return QVariant(item.id);
    case name:
        return QVariant(item.name);
    case price:
        return QVariant(item.price);
    case category:
        return QVariant(item.category);
    case image:
        return QVariant(item.image);

    }
    return QVariant();
}

bool ItemModel::setData(const QModelIndex &index, const QVariant &value, int role)
{

    if(!mList)
        return false;

     Item item =mList->items().at(index.row());
    switch (role) {
    case id:
         item.id=value.toInt();
        break;
    case name:
        item.name=value.toString();
        break;
    case price:
        item.price=value.toFloat();
        break;
    case category:
        item.category=value.toInt();
        break;
    case image:
        item.image=value.toString();
        break;
    }
    if (mList->setItemAt(index.row(),item)) {
        // FIXME: Implement me!
        emit dataChanged(index, index, {role});
        return true;
    }
    return false;
}

Qt::ItemFlags ItemModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable; // FIXME: Implement me!
}

QHash<int, QByteArray> ItemModel::roleNames() const
{
QHash<int,QByteArray> names;
names[id]="id";
names[name]="name";
names[category]="category";
names[price]="price";
names[image]="image";
return names;


}

ItemList *ItemModel::list() const
{

    return mList ;
}

void ItemModel::setList(ItemList *list)
{
    beginResetModel();
    if(mList)
    {
        mList->disconnect(this);
    }


 mList=list;


if(mList){

    connect(mList,&ItemList::preCategoryChanged,this,[=](){
         beginResetModel();
         qInfo()<<"list size: "<<list->items().size();
                 mList=list;

    });
    connect(mList,&ItemList::postCategoryChanged,this,[=](){

    endResetModel();

    });
    connect(mList,&ItemList::preItemAppended,this,[=](){
        const int index=mList->items().size();
        beginInsertRows(QModelIndex(),index,index);
    });

    connect(mList,&ItemList::postItemAppended,this,[=](){
           endInsertRows();

            });
    connect(mList,&ItemList::dataChanged,this,[=](int index){
        QModelIndex topLeft = createIndex(0,0);
        QModelIndex bottomRight = createIndex( rowCount() ,0);
        emit dataChanged( topLeft, bottomRight );
            });

    connect(mList,&ItemList::preItemRemoved,this,[=](int index){
            beginRemoveRows(QModelIndex(),index,index);
            });
    connect(mList,&ItemList::postItemRemoved,this,[=](){
            endRemoveRows();
            });
}
endResetModel();
}


