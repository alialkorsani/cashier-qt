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

const Item &oldItem=mItems.at(index);
if(oldItem.id==item.id
      &&  oldItem.name==item.name
         &&  oldItem.price==item.price
         &&  oldItem.image==item.image
        ){

    return false;
}
mItems[index]=item;
emit dataChanged(index);
return true;
}


void ItemList::appendItem(QVariantMap item)
{




 bool imageChanged=item.value("imageChanged").toBool();
 QString imagePath=item.value("image").toString();
 int id= item.value("id").toInt();
 int index=item.value("index").toInt();
 const bool isUpdate=item.value("isUpdate").toBool();

qInfo()<<"id:"<<item.value("id");
if(!isUpdate){
 emit preItemAppended();
}


if(imageChanged){

    QUrl url(imagePath);
    imagePath = QUuid::createUuid().toString(QUuid::WithoutBraces) +".png";
    QImage image(url.toLocalFile());
    image = image.scaled( 150, 150, Qt::KeepAspectRatio);
    image.save(IMAGES_PATH+ imagePath, "png");
    if(isUpdate){
        const Item &oldItem=mItems.at(index);
        if(oldItem.image!=""){
            QFile file (oldItem.image);
            bool success = file.remove();
            if (!success) {
                qDebug() << "Failed to remove file: " << file.errorString();
            }

        }

    }
}


QSqlQuery query ;
QString queryString;
if(isUpdate){
    queryString="UPDATE items SET name=:name,price=:price,category=:category,image=:image WHERE id=:id";
}else {
    queryString="INSERT INTO items (name,image,category,price) VALUES (:name,:image,:category,:price)";
}
    query.prepare(queryString);
    query.bindValue(":name", item.value("name"));
    query.bindValue(":price", item.value("price"));
      query.bindValue(":category", m_categoryId);
      query.bindValue(":image", imagePath);
      if(isUpdate){
       query.bindValue(":id", id);
      }
      if(query.exec()){

          if(!isUpdate){
           id= query.lastInsertId().toInt();
           }
       Item newItem={
             id,
            item["category"].toInt(),
            item["name"].toString(),
            item["price"].toFloat(),
           IMAGES_PATH+imagePath,
           };
       if(isUpdate){
          setItemAt(index,newItem);
          return;
        }
        mItems.append(newItem);
       emit postItemAppended();
      }else {
           qInfo()<<"category error name : " <<query.lastError().text();
      }






}

void ItemList::removeItem(int index)
{
    const Item &oldItem=mItems.at(index);

     emit preItemRemoved(index);
     QSqlQuery query ;
     query.prepare("DELETE FROM items WHERE id=:id");
     query.bindValue(":id", oldItem.id);

     if(query.exec()){
         if(oldItem.image!=""){
             QFile file (oldItem.image);
             file.remove();

         }
           mItems.removeAt(index);

     }


     emit postItemRemoved();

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

    emit preCategoryChanged();
    QSqlQuery query;
    query.prepare("SELECT * FROM items WHERE category=:category");
         query.bindValue(":category", newCategoryId);
    if(query.exec()){

        while(query.next()){

            int id= query.value( 0 ).toInt();
            int category=query.value( 1 ).toInt();
            QString name =query.value( 2 ).toString();
            float price=query.value( 3 ).toFloat();
            QString image =IMAGES_PATH+ query.value( 4 ).toString();

            mItems.append({id,category,name,price,image});


        }

        emit postCategoryChanged();
    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }


}
