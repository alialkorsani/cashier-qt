#include "categorModel.h"

Categories::Categories(QObject *parent)
    : QAbstractListModel(parent)
{
}

int Categories::rowCount(const QModelIndex &parent) const
{
    // For list models only the root node (an invalid parent) should return the list's size. For all
    // other (valid) parents, rowCount() should return 0 so that it does not become a tree model.
    if (parent.isValid())
        return 0;

    // FIXME: Implement me!
    return 100;
}

QVariant Categories::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    // FIXME: Implement me!

    switch (role) {
    case DoneRole:
        return QVariant(false);
     case DescriptionRole:
        return QVariant(QStringLiteral("description"));

    }
    return QVariant();
}

bool Categories::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (data(index, role) != value) {
        // FIXME: Implement me!
        emit dataChanged(index, index, {role});
        return true;
    }
    return false;
}

Qt::ItemFlags Categories::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable; // FIXME: Implement me!
}

QHash<int, QByteArray> Categories::roleNames() const
{
QHash<int,QByteArray> names;
names[DoneRole]="done";
names[DescriptionRole]="description";
return names;


}
