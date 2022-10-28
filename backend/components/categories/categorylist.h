#ifndef CATEGORYLIST_H
#define CATEGORYLIST_H

#include <QObject>
#include <QVector>
#include <QSqlQuery>
#include <QSqlError>
#include <QPixmap>
#include <QByteArray>
#include <QUrl>
#include <QBuffer>
struct CategoryItem
{
   QString id;
   QString name;
    QString itemColor;
    QString image;

};
class CategoryList : public QObject
{
    Q_OBJECT
public:
    explicit CategoryList(QObject *parent = nullptr);
QVector<CategoryItem> items() const ;

    bool setItemAt(int index,CategoryItem &item);
signals:
    void preItemAppended();
    void postItemAppended();

    void preItemRemoved(int index);
    void postItemRemoved();

public slots:
    void appendItem(QVariantMap item);
    void removeCompletedItem();
private:

    QVector<CategoryItem> mItems;
};

#endif // CATEGORYLIST_H
