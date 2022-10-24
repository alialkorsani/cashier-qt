#include "categorylist.h"

CategoryList::CategoryList(QObject *parent)
    : QObject{parent}
{
//    for(int i=0;i<1000000;i++){
//        mItems.append({true,QStringLiteral("Wash the car")});
//         mItems.append({false,QStringLiteral("Fix the sink")});

//    }
    QSqlQuery query;
    if(query.exec("SELECT * FROM categories")){

        while(query.next()){
             QString id= query.value( 0 ).toString();
            QString name =query.value( 1 ).toString();
            QString itemColor=query.value( 2 ).toString();
              QByteArray outByteArray = query.value( 3 ).toByteArray();
             //  QPixmap outPixmap = QPixmap();
              // outPixmap.loadFromData( outByteArray );
              //  QString image("data:image/jpg;base64,");
              //   image.append(QString::fromLatin1(outByteArray.toBase64().data()));



              mItems.append({true,name});

        }
        qInfo()<<"finished :" <<mItems.length();
       // emit categoriesChanged();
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
if(index==0||index>=mItems.size()){

    return false;
}
const CategoryItem &oldItem=mItems.at(index);
if(oldItem.done==item.done && oldItem.description==item.description){

    return false;
}
mItems[index]=item;
return true;
}

void CategoryList::appendItem()
{
    emit preItemAppended();
CategoryItem item;
item.done=false;
mItems.append(item);
emit postItemAppended();
}

void CategoryList::removeCompletedItem()
{
for(int i=0;i<mItems.size();){

   if(mItems.at(i).done){
       emit preItemRemoved(i);
       mItems.removeAt(i);
       emit postItemRemoved();
   }else{
    ++i;
   }
}
}
