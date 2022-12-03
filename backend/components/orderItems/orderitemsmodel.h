#ifndef ORDERITEMSMODEL_H
#define ORDERITEMSMODEL_H

#include <QAbstractListModel>
class OrderItemsList;
class OrderItemsModel : public QAbstractListModel
{
    Q_OBJECT
  Q_PROPERTY(OrderItemsList *list READ list WRITE setList CONSTANT)
public:
    explicit OrderItemsModel(QObject *parent = nullptr);
enum {
    id,
    name,
    count,
    itemId,
    categoryId,
    notes,
    price,
    orderId,
    discount

};
    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    // Editable:
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;

    Qt::ItemFlags flags(const QModelIndex& index) const override;
   virtual QHash<int,QByteArray> roleNames() const override ;

    OrderItemsList *list() const;
    void setList(OrderItemsList *list);

private:
    OrderItemsList *mList = nullptr;
};

#endif // ORDERITEMSMODEL_H
