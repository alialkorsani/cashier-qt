#ifndef ITEMLIST_H
#define ITEMLIST_H

#include <QObject>
#include <QVector>
#include <QSqlQuery>
#include <QSqlError>
#include <QPixmap>
#include <QUrl>
#include <QFile>
#include <QBuffer>
#include <QUUid>
#include <QSettings>

struct Item
{
int id;
int category;
QString name;
float price;
QString image;

};
class ItemList : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int categoryId READ categoryId WRITE setCategoryId NOTIFY categoryIdChanged)
public:
    explicit ItemList(QObject *parent = nullptr);
    QVector<Item> items() const;
    bool setItemAt(int index,const Item &item);
    const int &categoryId() const;


signals:
    void preCategoryChanged();
    void postCategoryChanged();

    void preItemAppended();
    void postItemAppended();

    void preItemRemoved(int index);
    void postItemRemoved();
    void categoryIdChanged();
    void dataChanged(int index);
public slots:
    void setCategoryId(const int &newCategoryId);

    void appendItem(QVariantMap item);

    void removeItem(int index);

private:
QVector <Item> mItems;
QSettings *settings = new QSettings("alialkorsani", "cashier");
QString IMAGES_PATH=settings->value("IMAGES_URL").toString()+"/";
int m_categoryId=-1;
};

#endif // ITEMLIST_H
