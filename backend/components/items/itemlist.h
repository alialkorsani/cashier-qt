#ifndef ITEMLIST_H
#define ITEMLIST_H

#include <QObject>
#include <QVector>
#include <QSqlQuery>
#include <QSqlError>
#include <QPixmap>
#include <QUrl>
#include <QBuffer>
struct Item
{
QString id;
QString category;
QString name;
QString itemColor;
QString price;
QString image;

};
class ItemList : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString categoryId READ categoryId WRITE setCategoryId CONSTANT)
public:
    explicit ItemList(QObject *parent = nullptr);
    QVector<Item> items() const;
    bool setItemAt(int index,const Item &item);

    const QString &categoryId() const;


signals:
    void preCategoryChanged();
    void postCategoryChanged();

    void preItemAppended();
    void postItemAppended();

    void preItemRemoved(int index);
    void postItemRemoved();
public slots:
    void setCategoryId(const QString &newCategoryId);

    void appendItem(QVariantMap item);

    void removeCompletedItems();
private:
QVector <Item> mItems;

QString m_categoryId;
};

#endif // ITEMLIST_H
