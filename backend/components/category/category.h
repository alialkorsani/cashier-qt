#ifndef CATEGORY_H
#define CATEGORY_H

#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include<QPixmap>
#include<QUrl>
#include<QByteArray>
#include<QBuffer>
#include<QFile>
#include<QImage>
class Category : public QObject
{
    Q_OBJECT
 //Q_PROPERTY(QVariantList categories READ categories WRITE addCategory NOTIFY categoriesChanged);
    Q_PROPERTY(QVariantList list READ list WRITE setList NOTIFY listChanged)
public:
    explicit Category(QObject *parent = nullptr);

 QVariantList list();
  void setList(QVariantList list);
signals:

void  listChanged();
void addCategorySuccess(QVariantMap category);
public slots:
   void addCategory(QVariantMap category);



private:
    QVariantList m_categories;
    QSqlDatabase db=QSqlDatabase::database();


};

#endif // CATEGORY_H
