#ifndef CURRENTORDERMODEL_H
#define CURRENTORDERMODEL_H

#include <QAbstractListModel>

class CurrentOrderList;

class CurrentOrderModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(CurrentOrderList *list READ list WRITE setList CONSTANT)

public:
    explicit CurrentOrderModel(QObject *parent = nullptr);
    enum {
        id,
        name,
        itemId,
        categoryName,
        categoryId,
        count,
        notes,
        price,
        discount,
    };
    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    // Editable:
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;

    Qt::ItemFlags flags(const QModelIndex& index) const override;
    virtual QHash<int, QByteArray> roleNames() const override;
     CurrentOrderList *list() const;
    void setList( CurrentOrderList *list);

private:

   CurrentOrderList *mList;
};

#endif // CURRENTORDERMODEL_H
