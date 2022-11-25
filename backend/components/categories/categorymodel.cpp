#include "categorymodel.h"
#include "categorylist.h"

CategoryModel::CategoryModel(QObject *parent)
    : QAbstractListModel(parent)
    ,mList(nullptr)
{
}

int CategoryModel::rowCount(const QModelIndex &parent) const
{
    // For list models only the root node (an invalid parent) should return the list's size. For all
    // other (valid) parents, rowCount() should return 0 so that it does not become a tree model.
    if (parent.isValid() || !mList)
        return 0;

    // FIXME: Implement me!
    return mList->items().size();
}

QVariant CategoryModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || !mList)
        return QVariant();


    const CategoryItem item =mList->items().at(index.row());
    switch (role) {
    case id:
        return QVariant(item.id);
    case name:
        return QVariant(item.name);
    case image:
        return QVariant(item.image);
    }
    return QVariant();
}

bool CategoryModel::setData(const QModelIndex &index, const QVariant &value, int role)
{

    if(!mList)
        return false;

     CategoryItem item =mList->items().at(index.row());
    switch (role) {
    case id:
         item.id=value.toInt();
        break;
        case name:
        item.name=value.toString();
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

Qt::ItemFlags CategoryModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable; // FIXME: Implement me!
}

QHash<int, QByteArray> CategoryModel::roleNames() const
{
QHash<int,QByteArray> names;
names[id]="id";
names[name]="name";
names[image]="image";
return names;

}

CategoryList *CategoryModel::list() const
{
return mList;
}

void CategoryModel::setList(CategoryList *list)
{
    beginResetModel();
    if(mList)
    {
        mList->disconnect(this);
    }
mList=list;
if(mList){
    connect(mList,&CategoryList::preItemAppended,this,[=](){
        const int index=mList->items().size();
        beginInsertRows(QModelIndex(),index,index);
    });

    connect(mList,&CategoryList::postItemAppended,this,[=](){
             endInsertRows();
            });

    connect(mList,&CategoryList::dataChanged,this,[=](int index){
        QModelIndex topLeft = createIndex(0,0);
        QModelIndex bottomRight = createIndex( rowCount() ,0);
        emit dataChanged( topLeft, bottomRight );
            });
    connect(mList,&CategoryList::preItemRemoved,this,[=](int index){
            beginRemoveRows(QModelIndex(),index,index);
            });
    connect(mList,&CategoryList::postItemRemoved,this,[=](){
            endRemoveRows();
            });
}
endResetModel();
}
