#ifndef CATEGORIES_H
#define CATEGORIES_H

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
#include<QVariant>

#include "category.h"
class Categories : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QList<Category*> categories READ categories WRITE setCategories NOTIFY categoriesChanged)
public:
    explicit Categories(QObject *parent = nullptr);

     QList<Category *> &categories() ;
    void setCategories(const QList<Category *> &newCategories);


signals:

    void categoriesChanged();


private:
    QList<Category *> m_categories;
};

#endif // CATEGORIES_H
