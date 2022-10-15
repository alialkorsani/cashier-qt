#ifndef ITEM_H
#define ITEM_H

#include <QObject>
#include <QVariantMap>
#include <QVariantList>
#include <QDebug>
#include <QImage>
#include <QBuffer>
class Item : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList list READ list WRITE setItems NOTIFY itemsChanged)
public:
    explicit Item(QObject *parent = nullptr);
  QVariantList list();

signals:
  void itemsChanged();
  void addItemSuccess(QVariantMap item);

public slots:
  void addItem(QVariantMap item);
   void setCategory(int category);
  void setItems(QVariantList items);
private:
  QVariantMap m_items;
  int m_category;
};

#endif // ITEM_H
