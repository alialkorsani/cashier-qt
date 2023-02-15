#ifndef COUPONMODEL_H
#define COUPONMODEL_H

#include <QAbstractListModel>
#include "couponlist.h"
class CouponModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(CouponList *list READ list WRITE setList CONSTANT)

public:
    explicit CouponModel(QObject *parent = nullptr);
    enum{
        id,
        off,
        fromDate,
        toDate,
        code,
        enabled,
        description,

    };
    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    // Editable:
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;

    Qt::ItemFlags flags(const QModelIndex& index) const override;
    virtual QHash<int,QByteArray> roleNames() const override;

    CouponList *list() const ;
    void setList(CouponList *list);
private:

    CouponList *mList;
};

#endif // COUPONMODEL_H
