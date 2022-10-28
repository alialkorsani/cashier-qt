#include "categorylist.h"

CategoryList::CategoryList(QObject *parent)
    : QObject{parent}
{
//    for(int i=0;i<1000000;i++){
//        mItems.append({true,QStringLiteral("Wash the car")});
//        mItems.append({false,QStringLiteral("Fix the sink")});
//    }
    QSqlQuery query;
    if(query.exec("SELECT * FROM categories")){

        while(query.next()){
            QString id= query.value( 0 ).toString();
            QString name =query.value( 1 ).toString();
            QString itemColor=query.value( 2 ).toString();
            QByteArray outByteArray = query.value( 3 ).toByteArray();
            QPixmap outPixmap = QPixmap();
             outPixmap.loadFromData( outByteArray );
            QString image("data:image/jpg;base64,");
             image.append(QString::fromLatin1(outByteArray.toBase64().data()));



              mItems.append({id,name,itemColor,image});

        }
        qInfo()<<"finished :" <<mItems.length();
       // emit categoriesChanged();
    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }

}

QVector<CategoryItem> CategoryList::items() const
{
 qInfo()<<"render :";
    return mItems;
}

bool CategoryList::setItemAt(int index, CategoryItem &item)
{
if(index==0||index>=mItems.size()){

    return false;
}
const CategoryItem &oldItem=mItems.at(index);
if(oldItem.id==item.id
      &&  oldItem.name==item.name
        &&  oldItem.itemColor==item.itemColor
         &&  oldItem.image==item.image){

    return false;
}
mItems[index]=item;
return true;
}

void CategoryList::appendItem(QVariantMap item)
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
    query.prepare("INSERT INTO categories (name,itemColor,image) VALUES (:name,:itemColor,:image)");
    query.bindValue(":name", item.value("name"));
     query.bindValue(":itemColor", item.value("itemColor"));
      query.bindValue(":image", imageData);
   if(query.exec()){
    qDebug() << "Last ID was:" << query.lastInsertId();

    QString image("data:image/jpg;base64,");
     image.append(QString::fromLatin1(imageData.toBase64().data()));


     CategoryItem newItem={
          query.lastInsertId().toString(),
           item["name"].toString(),
           item["itemColor"].toString(),
           image,
         };

      mItems.append(newItem);
  emit postItemAppended();
    }else {
   qInfo()<<"category error name : " <<query.lastError().text();
 }

}

void CategoryList::removeCompletedItem()
{
//for(int i=0;i<mItems.size();){

//   if(mItems.at(i).done){
//       emit preItemRemoved(i);
//       mItems.removeAt(i);
//       emit postItemRemoved();
//   }else{
//    ++i;
//   }
//}
}
