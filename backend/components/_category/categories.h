#ifndef CATEGORIES_H
#define CATEGORIES_H

#include <QAbstractListModel>

class Categories : public QAbstractListModel
{
    Q_OBJECT

public:
    explicit Categories(QObject *parent = nullptr);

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

private:
};

#endif // CATEGORIES_H
