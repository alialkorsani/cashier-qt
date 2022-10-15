#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QSqlDatabase>
#include <QDebug>
#include <QQmlContext>
#include "backend/components/category/category.h"
#include "backend/components/item/item.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QSqlDatabase db =QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("backend/services/database.db");
if(db.open()){
qInfo()<<"connected to database";
}else{
    qInfo()<<"connection faild";
}
    QQmlApplicationEngine engine;
    Category categories;
    Item items;
    engine.rootContext()->setContextProperty("categories",&categories);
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
