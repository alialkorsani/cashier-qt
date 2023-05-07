#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QSqlDatabase>
#include <QDebug>
#include <QQmlContext>
#include <QList>
#include "backend/components/items/itemmodel.h"
#include "backend/components/items/itemlist.h"

#include "backend/components/categories/categorymodel.h"
#include "backend/components/categories/categorylist.h"

#include "backend/components/orders/ordermodel.h"
#include "backend/components/orders/orderlist.h"

#include "backend/components/orderItems/orderitemsmodel.h"
#include "backend/components/orderItems/orderitemslist.h"

#include "backend/components/coupons/couponmodel.h"
#include "backend/components/coupons/couponlist.h"

#include "backend/components/currentorder/currentordermodel.h"
#include "backend/components/currentorder/currentorderlist.h"
#include "backend/components/settings/settings.h"

#include "backend/components/printer/printer.h"


#include <QVariant>
#include <QList>
#include <QVariant>

int main(int argc, char *argv[])
{
    qmlRegisterType<CategoryModel>("CategoryModel",1,0,"CategoryModel");
    qmlRegisterType<ItemModel>("ItemModel",1,0,"ItemModel");
    qmlRegisterType<OrderModel>("OrderModel",1,0,"OrderModel");
    qmlRegisterType<OrderItemsModel>("OrderItemsModel",1,0,"OrderItemsModel");
    qmlRegisterType<CurrentOrderModel>("CurrentOrderModel",1,0,"CurrentOrderModel");
    qmlRegisterType<CouponModel>("CouponModel",1,0,"CouponModel");

    qmlRegisterUncreatableType<CategoryList>("CategoryList",1,0,"CategoryList","CategoryList should not be created in qml");
    qmlRegisterUncreatableType<ItemList>("ItemList",1,0,"ItemList","ItemList should not be created in qml");
    qmlRegisterUncreatableType<CurrentOrderList>("CurrentOrderList",1,0,"CurrentOrderList","CurrentOrderList should not be created in qml");
    qmlRegisterUncreatableType<OrderList>("OrderList",1,0,"OrderList","CurrentOrderList should not be created in qml");
    qmlRegisterUncreatableType<OrderItemsList>("OrderItemsList",1,0,"OrderItemsList","OrderItemsList should not be created in qml");
    qmlRegisterUncreatableType<CouponList>("CouponList",1,0,"CouponList","CouponList should not be created in qml");

    qmlRegisterSingletonType<Settings>("App.settings", 1, 0, "Settings", Settings::settings_provider);
    qmlRegisterSingletonType<Printer>("App.printer", 1, 0, "Printer", Printer::printer_provider);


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
    ItemList itemList;
    CurrentOrderList currentOrderList;
    OrderList orderList;
    OrderItemsList orderItemsList;
    CouponList couponList;



    if(categoryList.items().size()>0){
        itemList.setCategoryId( categoryList.items().at(0).id);
    }

    QObject::connect(&currentOrderList,&CurrentOrderList::orderInserted,&orderList,&OrderList::appendItem);
    QObject::connect(&currentOrderList,&CurrentOrderList::orderUpdated,&orderList,&OrderList::setItemAt);

    engine.rootContext()->setContextProperty("categoryList",&categoryList);
    engine.rootContext()->setContextProperty("itemList",&itemList);
    engine.rootContext()->setContextProperty("currentOrderList",&currentOrderList);
    engine.rootContext()->setContextProperty("orderList",&orderList);
    engine.rootContext()->setContextProperty("orderItemsList",&orderItemsList);
    engine.rootContext()->setContextProperty("couponList",&couponList);




    //QList<Category *> list= categories.categories() ;
    //list.append(new Category("1","ali","#000","x"));







    const QUrl url(u"qrc:/cashier/main.qml"_qs);
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);


    return app.exec();
}
