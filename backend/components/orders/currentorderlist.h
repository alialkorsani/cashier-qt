#ifndef CURRENTORDERLIST_H
#define CURRENTORDERLIST_H

#include <QObject>
#include <QVector>
#include <QVariantMap>
struct OrderItem
{
  QString  id;
  QString  name;
  QString itemId;
  QString  categoryName;
  QString  categoryId;
  int  count;
  QStringList  notes;
  int  price;
  int  discount;
};
class CurrentOrderList : public QObject
{
    Q_OBJECT
public:
    explicit CurrentOrderList(QObject *parent = nullptr);
      QVector<OrderItem> items() const;
      bool setItemAt(int index, const OrderItem &item);

signals:
    void preCategoryChanged();
    void postCategoryChanged();

    void preItemAppended();
    void postItemAppended();

    void preItemRemoved(int index);
    void postItemRemoved();
public slots:
    void appendItem(QVariantMap item);
   void removeCompletedItem();
private:
QVector<OrderItem> mItems;

};

#endif // CURRENTORDERLIST_H
