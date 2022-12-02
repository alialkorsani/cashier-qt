#include "orderitemsmodel.h"

OrderItemsModel::OrderItemsModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int OrderItemsModel::rowCount(const QModelIndex &parent) const
{
    // For list models only the root node (an invalid parent) should return the list's size. For all
    // other (valid) parents, rowCount() should return 0 so that it does not become a tree model.
    if (parent.isValid())
        return 0;

    // FIXME: Implement me!
    return 100;
}

QVariant OrderItemsModel::data(const QModelIndex &index, int role) const
{
//    if (!index.isValid() || !mList)
//        return QVariant();

   // const Item item =mList->items().at(index.row());
    switch (role) {
    case id:
        return QVariant("item.id");
    case name:
        return QVariant("item.name");
    case count:
        return QVariant("item.count");
    case notes:
        return QVariant("item.notes");
    case price:
        return QVariant("item.price");
    case discount:
        return QVariant("item.discount");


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
names[count]="count";
names[notes]="notes";
names[price]="price";
names[discount]="discount";
return names;
}
