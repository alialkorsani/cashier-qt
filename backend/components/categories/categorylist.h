#ifndef CATEGORYLIST_H
#define CATEGORYLIST_H

#include <QObject>
#include <QVector>
#include <QSqlQuery>
#include <QSqlError>
#include <QPixmap>
#include <QByteArray>
#include <QUrl>
#include <QFile>
#include <QBuffer>
#include <QUUid>

struct CategoryItem
{
   int id;
   QString name;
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

    void dataChanged(int index);

public slots:
    void appendItem(QVariantMap item);
    void removeItem(int index);


private:

    QVector<CategoryItem> mItems;
};

#endif // CATEGORYLIST_H
