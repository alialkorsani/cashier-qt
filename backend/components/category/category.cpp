#include "category.h"

Category::Category(QObject *parent)
    : QObject{parent}
{
QSqlQuery query;
//query.prepare("SELECT * FROM categories");

if(query.exec("SELECT * FROM cateogries")){

    while(query.next()){

         QVariantMap row;
         row["id"]=query.value( 0 ).toInt();
         row["name"]=query.value( 1 ).toString();
          row["categoryColor"]=query.value( 2 ).toString();
          QByteArray outByteArray = query.value( 3 ).toByteArray();
           QPixmap outPixmap = QPixmap();
           outPixmap.loadFromData( outByteArray );
            QString image("data:image/jpg;base64,");
             image.append(QString::fromLatin1(outByteArray.toBase64().data()));
              row["image"]=image;


         m_categories.append(row);

    }
    qInfo()<<"finished";
}else {
    qInfo()<<"query error"<<query.lastError().text();
}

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
   qInfo()<<"slot addCategory called"<< category.value("image");

   QUrl url(category.value("image").toString());
   QImage image(url.toLocalFile());
   QImage small = image.scaled( 150, 150, Qt::KeepAspectRatio);
   QByteArray imageData;
   QBuffer buffer(&imageData);
   buffer.open(QIODevice::WriteOnly);
   small.save(&buffer, "png");
   QSqlQuery query ;
   query.prepare("INSERT INTO cateogries (name,categoryColor,image) VALUES (:name,:categoryColor,:image)");
   query.bindValue(":name", category.value("name"));
    query.bindValue(":categoryColor", category.value("categoryColor"));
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







