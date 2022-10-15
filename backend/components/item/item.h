#ifndef ITEM_H
#define ITEM_H

#include <QObject>
#include <QVariantMap>
#include <QVariantList>
#include <QDebug>
#include <QImage>
#include <QBuffer>
#include <QSqlQuery>
#include <QSqlError>
#include <QPixmap>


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
   void setCategory(QString category);
  void setItems(QVariantList items);
private:
  QVariantMap m_items;
  QString m_category;
};

#endif // ITEM_H
