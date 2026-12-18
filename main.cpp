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
#include "backend/components/database/database.h"

#include "backend/components/accounts/accounts.h"


#include <QVariant>
#include <QList>
#include <QVariant>
#include <QProcess>


int main(int argc, char *argv[])
{
    qmlRegisterType<CategoryModel>("CategoryModel",1,0,"CategoryModel");
    qmlRegisterType<ItemModel>("ItemModel",1,0,"ItemModel");
    qmlRegisterType<OrderModel>("OrderModel",1,0,"OrderModel");
    qmlRegisterType<OrderItemsModel>("OrderItemsModel",1,0,"OrderItemsModel");
    qmlRegisterType<CurrentOrderModel>("CurrentOrderModel",1,0,"CurrentOrderModel");
    qmlRegisterType<CouponModel>("CouponModel",1,0,"CouponModel");
    qmlRegisterType<Database>("Database",1,0,"Database");
    qmlRegisterType<Accounts>("Accounts",1,0,"Accounts");

    qmlRegisterUncreatableType<CategoryList>("CategoryList",1,0,"CategoryList","CategoryList should not be created in qml");
    qmlRegisterUncreatableType<ItemList>("ItemList",1,0,"ItemList","ItemList should not be created in qml");
    qmlRegisterUncreatableType<CurrentOrderList>("CurrentOrderList",1,0,"CurrentOrderList","CurrentOrderList should not be created in qml");
    qmlRegisterUncreatableType<OrderList>("OrderList",1,0,"OrderList","CurrentOrderList should not be created in qml");
    qmlRegisterUncreatableType<OrderItemsList>("OrderItemsList",1,0,"OrderItemsList","OrderItemsList should not be created in qml");
    qmlRegisterUncreatableType<CouponList>("CouponList",1,0,"CouponList","CouponList should not be created in qml");
    qmlRegisterUncreatableType<Database>("Database",1,0,"Database","Database should not be created in qml");
    qmlRegisterUncreatableType<Accounts>("Accounts",1,0,"Accounts","Accounts should not be created in qml");

    qmlRegisterSingletonType<Settings>("App.settings", 1, 0, "Settings", Settings::settings_provider);
    qmlRegisterSingletonType<Printer>("App.printer", 1, 0, "Printer", Printer::printer_provider);


    QGuiApplication app(argc, argv);
    app.setOrganizationName("alialkorsani");
    app.setApplicationName("cashier");

    Database db;

    db.connectToDatabase();

    QQmlApplicationEngine engine;
    CategoryList categoryList;
    ItemList itemList;
    CurrentOrderList currentOrderList;
    OrderList orderList;
    OrderItemsList orderItemsList;
    CouponList couponList;
    Accounts accounts;
    Settings *settings = Settings::getInstance();



    if(categoryList.items().size()>0){
        itemList.setCategoryId( categoryList.items().at(0).id);
    }

    QObject::connect(&currentOrderList,&CurrentOrderList::orderInserted,&orderList,&OrderList::appendItem);
    QObject::connect(&currentOrderList,&CurrentOrderList::orderUpdated,&orderList,&OrderList::setItemAt);
    QObject::connect(settings,&Settings::activeCouponChanged,&currentOrderList,&CurrentOrderList::applyActiveCoupon);

    engine.rootContext()->setContextProperty("categoryList",&categoryList);
    engine.rootContext()->setContextProperty("itemList",&itemList);
    engine.rootContext()->setContextProperty("currentOrderList",&currentOrderList);
    engine.rootContext()->setContextProperty("orderList",&orderList);
    engine.rootContext()->setContextProperty("orderItemsList",&orderItemsList);
    engine.rootContext()->setContextProperty("couponList",&couponList);
    engine.rootContext()->setContextProperty("database",&db);
    engine.rootContext()->setContextProperty("accounts",&accounts);




    //QList<Category *> list= categories.categories() ;
    //list.append(new Category("1","ali","#000","x"));







    const QUrl url(QStringLiteral("qrc:/cashier/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);


    int returnCode = app.exec();

    if (returnCode == 1000) {
        QProcess::startDetached(qApp->arguments()[0], qApp->arguments());
    }

    return returnCode;

}
