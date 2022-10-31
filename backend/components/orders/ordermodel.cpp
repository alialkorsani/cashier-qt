#include "ordermodel.h"

OrderModel::OrderModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int OrderModel::rowCount(const QModelIndex &parent) const
{
    // For list models only the root node (an invalid parent) should return the list's size. For all
    // other (valid) parents, rowCount() should return 0 so that it does not become a tree model.
    if (parent.isValid())
        return 0;

    // FIXME: Implement me!
    return 100;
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
    if (data(index, role) != value) {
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
