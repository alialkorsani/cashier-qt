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
    Q_PROPERTY(float totalPrice READ totalPrice WRITE setTotalPrice NOTIFY totalPriceChanged)
public:
    explicit CurrentOrderList(QObject *parent = nullptr);
      QVector<OrderItem> items() const;


      float totalPrice() const;
      void setTotalPrice(float newTotalPrice);

signals:
    void preCategoryChanged();
    void postCategoryChanged();

    void preItemAppended();
    void postItemAppended();

    void preItemRemoved(int index);
    void postItemRemoved();
    void totalPriceChanged();

public slots:
    void appendItem(QVariantMap item);
    void removeCompletedItem();
     bool setItemAt(int index, const OrderItem &item);

private:
QVector<OrderItem> mItems;

float m_totalPrice;
};

#endif // CURRENTORDERLIST_H
