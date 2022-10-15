#include "item.h"

Item::Item(QObject *parent)
    : QObject{parent}
{

}

QVariantList Item::list()
{

  QVariantList items;
  if(!m_items.contains(m_category)){
      qInfo()<<"looking in db:"<<m_category;
      QSqlQuery query;
      query.prepare("SELECT * FROM items WHERE category=:category");
      query.bindValue(":category",m_category.toInt());
if(query.exec()){
    while(query.next()){
         QVariantMap row;
         row["id"]=query.value( 0 ).toInt();
          row["category"]=query.value( 1 ).toString();
         row["name"]=query.value( 2 ).toString();
          row["itemColor"]=query.value( 3 ).toString();
          QByteArray outByteArray = query.value( 4 ).toByteArray();
           row["price"]=query.value( 5 ).toString();

           QPixmap outPixmap = QPixmap();
           outPixmap.loadFromData( outByteArray );
            QString image("data:image/jpg;base64,");
             image.append(QString::fromLatin1(outByteArray.toBase64().data()));
              row["image"]=image;


         items.append(row);

    }

    m_items[m_category]=items;
}else {
    qInfo()<<"category error name : " <<query.lastError().text();

}

  }else {
      items=m_items[m_category].toList();
  }


  return items;
}

void Item::addItem( QVariantMap item)
{
 qInfo()<<"items"<<m_category;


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
      query.bindValue(":category", m_category);
      query.bindValue(":image", imageData);

      if(query.exec()){
       qDebug() << "Last ID was:" << query.lastInsertId();
       item["id"]=query.lastInsertId();
       QString image("data:image/jpg;base64,");
       image.append(QString::fromLatin1(imageData.toBase64().data()));
       item["image"]=image;

       QVariantList list;
       if(!m_items.contains(m_category)){
          m_items[m_category]=list;
       }
 list=m_items[m_category].toList();
 list.append(item);
  m_items[m_category]=list;
       emit addItemSuccess(item);
       }else {
      qInfo()<<"category error name : " <<query.lastError().text();
    }
}

void Item::setCategory(QString category)
{
     m_category=category;
    qInfo()<<"selected category: "<<m_category;

}

void Item::setItems( QVariantList items)
{

}
