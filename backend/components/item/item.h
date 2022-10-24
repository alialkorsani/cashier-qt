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
    Q_PROPERTY(QVariantList list READ list CONSTANT)
    Q_PROPERTY(QVariantMap menu READ menu WRITE setMenu NOTIFY menuChanged)


public:
    explicit Item(QObject *parent = nullptr);
   QVariantList list();
   QVariantMap menu();

signals:
  void itemsChanged();
  void menuChanged();
  void addItemSuccess(QVariantMap item);

public slots:
  void addItem(QVariantMap item);
  void setCategory(QString category);
  void setItems(QVariantList items);
  void setMenu(QVariantMap item);
  void getMenu();
private:
  QVariantMap m_items;
  QString m_category;
};

#endif // ITEM_H
