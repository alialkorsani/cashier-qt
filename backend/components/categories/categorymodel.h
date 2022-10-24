#ifndef CATEGORYMODEL_H
#define CATEGORYMODEL_H

#include <QAbstractListModel>

class CategoryList;

class CategoryModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(CategoryList *list READ list WRITE setList CONSTANT)
public:
    explicit CategoryModel(QObject *parent = nullptr);


enum{
    DoneRole=Qt::UserRole,
    DescriptionRole
};
    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    // Editable:
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;

    Qt::ItemFlags flags(const QModelIndex& index) const override;

    virtual QHash<int,QByteArray> roleNames() const override;

    CategoryList *list() const ;
    void setList(CategoryList *list);
private:

    CategoryList *mList;
};

#endif // CATEGORYMODEL_H
