#include "itemlist.h"

ItemList::ItemList(QObject *parent)
    : QObject{parent}
{

}

QVector<Item> ItemList::items() const
{

    return mItems;
}

bool ItemList::setItemAt(int index, const Item &item)
{
if(index==0||index>=mItems.size()){

    return false;
}
const Item &oldItem=mItems.at(index);
if(oldItem.id==item.id
      &&  oldItem.name==item.name
        &&  oldItem.itemColor==item.itemColor
         &&  oldItem.price==item.price
         &&  oldItem.image==item.image
        ){

    return false;
}
mItems[index]=item;
return true;
}


void ItemList::appendItem(QVariantMap item)
{
emit preItemAppended();

    QUrl url(item.value("image").toString());
    QImage image(url.toLocalFile());
     image = image.scaled( 150, 150, Qt::KeepAspectRatio);
    QByteArray imageData;
    QBuffer buffer(&imageData);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "png");

    QSqlQuery query ;
    query.prepare("INSERT INTO items (name,itemColor,image,category,price) VALUES (:name,:itemColor,:image,:category,:price)");
    query.bindValue(":name", item.value("name"));
    query.bindValue(":price", item.value("price"));
     query.bindValue(":itemColor", item.value("itemColor"));
      query.bindValue(":category", m_categoryId);
      query.bindValue(":image", imageData);

      if(query.exec()){
       qDebug() << "Last ID was:" << query.lastInsertId();

       QString image("data:image/jpg;base64,");
       image.append(QString::fromLatin1(imageData.toBase64().data()));


       Item newItem={
            query.lastInsertId().toString(),
            item["category"].toString(),
            item["name"].toString(),
            item["itemColor"].toString(),
            item["price"].toString(),
            image,
           };
           mItems.append(newItem);
       emit postItemAppended();
      }else {
           qInfo()<<"category error name : " <<query.lastError().text();
      }






}

void ItemList::removeCompletedItems()
{

}



const int &ItemList::categoryId() const
{
    return m_categoryId;
}

void ItemList::setCategoryId(const int &newCategoryId)
{

    mItems.clear();
    m_categoryId = newCategoryId;
    emit categoryIdChanged();
    qInfo()<<"category changed:"<<newCategoryId;
    emit preCategoryChanged();
    QSqlQuery query;
query.prepare("SELECT * FROM items WHERE category=:category");
         query.bindValue(":category", newCategoryId);
    if(query.exec()){

        while(query.next()){

            QString id= query.value( 0 ).toString();
            QString category=query.value( 1 ).toString();
            QString name =query.value( 2 ).toString();
            QString itemColor=query.value( 3 ).toString();
            QString price=query.value( 4 ).toString();
            QByteArray outByteArray = query.value( 5 ).toByteArray();
            QPixmap outPixmap = QPixmap();
               outPixmap.loadFromData( outByteArray );
                QString image("data:image/jpg;base64,");
                 image.append(QString::fromLatin1(outByteArray.toBase64().data()));

              mItems.append({id,category,name,itemColor,price,image});


        }
        qInfo()<<"finished :" <<mItems.length();
      // emit categoriesChanged();
        emit postCategoryChanged();
    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }


}
