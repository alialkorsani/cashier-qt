#include "couponmodel.h"

CouponModel::CouponModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int CouponModel::rowCount(const QModelIndex &parent) const
{
    // For list models only the root node (an invalid parent) should return the list's size. For all
    // other (valid) parents, rowCount() should return 0 so that it does not become a tree model.
    if (parent.isValid() || !mList)
        return 0;

    // FIXME: Implement me!
    return mList->items().size();
}

QVariant CouponModel::data(const QModelIndex &index, int role) const
{


    if (!index.isValid() || !mList)
        return QVariant();


    const CouponItem item =mList->items().at(index.row());
    switch (role) {
    case id:
        return QVariant(item.id);
    case off:
        return QVariant(item.off);
    case fromDate:
        return QVariant(item.fromDate);
    case toDate:
        return QVariant(item.toDate);
    case code:
        return QVariant(item.code);
    case enabled:
        return QVariant(item.enabled);
    case description:
        return QVariant(item.description);
    }
    return QVariant();
}

bool CouponModel::setData(const QModelIndex &index, const QVariant &value, int role)
{

    if(!mList)
        return false;

     CouponItem item =mList->items().at(index.row());
    switch (role) {

    case id:
         item.id=value.toInt();
        break;
        case off:
        item.off=value.toBool();
         break;
    case fromDate:
        item.fromDate=value.toString();
         break;
    case toDate:
        item.toDate=value.toString();
         break;
    case code:
        item.code=value.toString();
         break;
    case enabled:
        item.enabled=value.toBool();
         break;
    case description:
        item.description=value.toString();
         break;
    }

    if (mList->setItemAt(index.row(),item)) {
        // FIXME: Implement me!
        emit dataChanged(index, index, {role});
        return true;
    }
    return false;
}

Qt::ItemFlags CouponModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable; // FIXME: Implement me!
}

QHash<int, QByteArray> CouponModel::roleNames() const
{
QHash<int,QByteArray> names;

names[id]="id";
names[off]="off";
names[fromDate]="fromDate";
names[toDate]="toDate";
names[code]="code";
names[enabled]="enabled";
names[description]="description";
return names;
}

CouponList *CouponModel::list() const
{
return mList;
}

void CouponModel::setList(CouponList *list)
{
    beginResetModel();
    if(mList)
    {
        mList->disconnect(this);
    }
mList=list;
if(mList){
    connect(mList,&CouponList::preItemAppended,this,[=](){
        const int index=mList->items().size();
        beginInsertRows(QModelIndex(),index,index);
    });

    connect(mList,&CouponList::postItemAppended,this,[=](){
             endInsertRows();
            });

    connect(mList,&CouponList::dataChanged,this,[=](int index){
        QModelIndex topLeft = createIndex(0,0);
        QModelIndex bottomRight = createIndex( rowCount() ,0);
        emit dataChanged( topLeft, bottomRight );
            });
    connect(mList,&CouponList::preItemRemoved,this,[=](int index){
            beginRemoveRows(QModelIndex(),index,index);
            });
    connect(mList,&CouponList::postItemRemoved,this,[=](){
            endRemoveRows();
            });
}
endResetModel();
}
