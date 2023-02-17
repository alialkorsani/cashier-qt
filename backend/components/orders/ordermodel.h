#ifndef ORDERMODEL_H
#define ORDERMODEL_H
#include <QAbstractListModel>
class OrderList;
class CurrentOrderList;

class OrderModel : public QAbstractListModel
{
    Q_OBJECT
  Q_PROPERTY(OrderList *list READ list WRITE setList CONSTANT)
    CurrentOrderList *currentOrder;


public:
    explicit OrderModel(QObject *parent = nullptr);

    enum {
        id,
        totalPrice,
        date,
        orderNumber,
        discount,
        orderType,
        taxes,
        status,
        coupon
    };
    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    // Editable:
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;

    Qt::ItemFlags flags(const QModelIndex& index) const override;

    virtual QHash<int,QByteArray> roleNames() const override;

    OrderList *list() const ;
    void setList(OrderList *list);

private:

    OrderList *mList;

};

#endif // ORDERMODEL_H
