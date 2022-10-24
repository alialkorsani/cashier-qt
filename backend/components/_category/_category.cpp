#include "_category.h"

Category::Category(QObject *parent)
    : QObject{parent}
{

}

QVariantList Category::list()
{
    return m_categories;
}

void Category::setList(QVariantList category)
{
    qInfo()<<"slot called";
}

void Category::addCategory(QVariantMap category)
{

   QUrl url(category.value("image").toString());
   QImage image(url.toLocalFile());
    image = image.scaled( 150, 150, Qt::KeepAspectRatio);
   QByteArray imageData;
   QBuffer buffer(&imageData);
   buffer.open(QIODevice::WriteOnly);
   image.save(&buffer, "png");
   QSqlQuery query ;
   query.prepare("INSERT INTO categories (name,itemColor,image) VALUES (:name,:itemColor,:image)");
   query.bindValue(":name", category.value("name"));
    query.bindValue(":itemColor", category.value("itemColor"));
     query.bindValue(":image", imageData);
  if(query.exec()){
   qDebug() << "Last ID was:" << query.lastInsertId();
   category["id"]=query.lastInsertId();
   QString image("data:image/jpg;base64,");
    image.append(QString::fromLatin1(imageData.toBase64().data()));
     category["image"]=image;



   m_categories.append(category);
   emit addCategorySuccess(category);
   }else {
  qInfo()<<"category error name : " <<query.lastError().text();
}

}


void Category::getCategories(){

    QSqlQuery query;

    if(query.exec("SELECT * FROM categories")){

        while(query.next()){

             QVariantMap row;
             row["id"]=query.value( 0 ).toInt();
             row["name"]=query.value( 1 ).toString();
              row["itemColor"]=query.value( 2 ).toString();
              QByteArray outByteArray = query.value( 3 ).toByteArray();
               QPixmap outPixmap = QPixmap();
               outPixmap.loadFromData( outByteArray );
                QString image("data:image/jpg;base64,");
                 image.append(QString::fromLatin1(outByteArray.toBase64().data()));
                  row["image"]=image;


             m_categories.append(row);

        }
        qInfo()<<"finished";
       // emit categoriesChanged();
    }else {
        qInfo()<<"query error"<<query.lastError().text();
    }

}




