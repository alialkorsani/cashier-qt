#include "_categories.h"

Categories::Categories(QObject *parent)
    : QObject{parent}
{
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



       m_categories.append(new Category(id,name,itemColor,image));

     }
     qInfo()<<"finished :" <<m_categories.length();
    // emit categoriesChanged();
 }else {
     qInfo()<<"query error"<<query.lastError().text();
 }
}



 QList<Category *> &Categories::categories()
{
    return m_categories;
}

void Categories::setCategories(const QList<Category *> &newCategories)
{
    if (m_categories == newCategories)
        return;
    m_categories = newCategories;
    emit categoriesChanged();
}
