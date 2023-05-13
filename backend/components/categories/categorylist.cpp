#include "categorylist.h"

CategoryList::CategoryList(QObject *parent)
    : QObject{parent}
{

    QSqlQuery query;
    if(query.exec("SELECT * FROM categories")){

        while(query.next()){
            int id= query.value( 0 ).toInt();
            QString name =query.value( 1 ).toString();
            QString image = IMAGES_PATH+query.value( 2 ).toString();
            mItems.append({id,name,image});

        }


    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }

}

QVector<CategoryItem> CategoryList::items() const
{
    return mItems;
}

bool CategoryList::setItemAt(int index, CategoryItem &item)
{

const CategoryItem &oldItem=mItems.at(index);
if(oldItem.id==item.id
      &&  oldItem.name==item.name
         &&  oldItem.image==item.image){

    return false;
}

mItems[index]=item;
emit dataChanged(index);
return true;
}



void CategoryList::appendItem(QVariantMap item)
{

 bool imageChanged=item.value("imageChanged").toBool();
 QString imagePath=item.value("image").toString();
 QString name=item.value("name").toString();
 int id=item.value("id").toInt();
 int index=item.value("index").toInt();
 const bool isUpdate=item.value("isUpdate").toBool();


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
            const CategoryItem &oldItem=mItems.at(index);
            if(oldItem.image!=""){


                QFile file ( oldItem.image);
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
        queryString="UPDATE categories SET name=:name,image=:image WHERE id=:id";
    }else {
        queryString="INSERT INTO categories (name,image) VALUES (:name,:image)";
    }
    query.prepare(queryString);
    query.bindValue(":name", name);
    query.bindValue(":image", imagePath);
    if(isUpdate){
     query.bindValue(":id", id);
    }

   if(query.exec()){

     if(!isUpdate){
      id= query.lastInsertId().toInt();
      }
       CategoryItem newItem={
       id,
       name,
      IMAGES_PATH+ imagePath,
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

void CategoryList::removeItem(int index)
{
     const CategoryItem &oldItem=mItems.at(index);
     emit preItemRemoved(index);
     QSqlQuery query ;
     query.prepare("DELETE FROM categories WHERE id=:id");
     query.bindValue(":id", oldItem.id);

     if(query.exec()){
      if(oldItem.image!=""){
          QFile file (oldItem.image);
          file.remove();
      }

     }
        mItems.removeAt(index);


     emit postItemRemoved();

}
