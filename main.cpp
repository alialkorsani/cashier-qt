#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QSqlDatabase>
#include <QDebug>
#include <QQmlContext>
#include <QList>
#include "backend/components/item/item.h"
#include "backend/components/categories/categorymodel.h"
#include "backend/components/categories/categorylist.h"


#include <QVariant>
#include <QList>
#include <QVariant>

int main(int argc, char *argv[])
{
    qmlRegisterType<CategoryModel>("CategoryModel",1,0,"CategoryModel");
qmlRegisterUncreatableType<CategoryList>("CategoryList",1,0,"CategoryList","CategoryList should not be created in qml");


    QGuiApplication app(argc, argv);
    QSqlDatabase db =QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("backend/services/database.db");
if(db.open()){
qInfo()<<"connected to database";
}else{
    qInfo()<<"connection faild";
}
    QQmlApplicationEngine engine;
   CategoryList categoryList;
engine.rootContext()->setContextProperty("categoryList",&categoryList);

//QList<Category *> list= categories.categories() ;
//list.append(new Category("1","ali","#000","x"));

    Item items;
    engine.rootContext()->setContextProperty("items",&items);




    const QUrl url(u"qrc:/cashier/main.qml"_qs);
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
      engine.load(url);


      return app.exec();
}
