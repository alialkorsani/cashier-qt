cmake_minimum_required(VERSION 3.16)


project(cashier VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.2 COMPONENTS Quick Sql PrintSupport Network  REQUIRED)

qt_add_executable(appcashier
     resources.qrc
     main.cpp

     backend/components/categories/categorymodel.h
     backend/components/categories/categorymodel.cpp
     backend/components/categories/categorylist.h
     backend/components/categories/categorylist.cpp

     backend/components/items/itemmodel.h
     backend/components/items/itemmodel.cpp
     backend/components/items/itemlist.h
     backend/components/items/itemlist.cpp

     backend/components/orders/order.h
     backend/components/orders/ordermodel.h
     backend/components/orders/ordermodel.cpp
     backend/components/orders/orderlist.h
     backend/components/orders/orderlist.cpp

     backend/components/orderitems/orderitem.h
     backend/components/orderItems/orderitemsmodel.h
     backend/components/orderItems/orderitemsmodel.cpp
     backend/components/orderItems/orderitemslist.h
     backend/components/orderItems/orderitemslist.cpp

     backend/components/currentorder/currentordermodel.h
     backend/components/currentorder/currentordermodel.cpp
     backend/components/currentorder/currentorderlist.h
     backend/components/currentorder/currentorderlist.cpp
     backend/components/settings/settings.h
     backend/components/settings/settings.cpp

     backend/components/coupons/Coupon.h
     backend/components/coupons/couponmodel.h
     backend/components/coupons/couponmodel.cpp
     backend/components/coupons/couponlist.h
     backend/components/coupons/couponlist.cpp

     backend/components/printer/printer.h
     backend/components/printer/printer.cpp
)

qt_add_qml_module(appcashier
    URI cashier
    VERSION 1.0
    QML_FILES


           main.qml
           #COMPONENTS
           components/Card.qml
           components/GridSection.qml
           components/MenuCard.qml
           components/ButtonFilled.qml
           components/TextInput.qml
           components/ColorPicker.qml
           components/ColorButton.qml
           components/CategoryCard.qml
           components/OrderCard.qml
           components/AppBar.qml
           components/Page.qml
           components/Dialog.qml
           components/ItemCard.qml
           components/NumberButton.qml
           components/ContextMenuBackground.qml
           components/ContextMenuItem.qml
           components/ConfirmationMessage.qml
           components/EmptyState.qml
           components/RoundCloseButton.qml
           components/DrawerRouterButton.qml
           components/SettingItem.qml
           components/TableHead.qml
           components/TableData.qml
           components/CouponCard.qml
           components/DatePicker.qml

           #MODELS

           models/OrderTypes.qml

           #SCREENS.HOME
           screens/home/Stack.qml
           screens/home/HomeScreen.qml
           screens/home/CurrentOrder.qml

           #SCREENS.CATEGORIES
            screens/categories/Stack.qml
           screens/categories/CategoriesScreen.qml
           screens/categories/CreateCategoryPopup.qml

           #SCREENS.ITEMS
           screens/items/ItemsScreen.qml
           screens/items/CreateItemPopup.qml

           #SCREENS.ORDERS
           screens/orders/Stack.qml
           screens/orders/OrdersScreen.qml
           screens/orders/OrderItemsScreen.qml
           screens/orders/components/FilterOptions.qml
           screens/orders/components/DateFilter.qml
           screens/orders/components/OrderTypeFilter.qml

           #SCREENS.COUPONS
           screens/coupons/CouponsScreen.qml
           screens/coupons/CreateCouponPopup.qml

            #SCREENS.SETTINGS
            screens/settings/Main.qml
            screens/settings/components/PercentageInput.qml


           #OTHERS
           theme/theme.qml
           icons/Icon.qml
           icons/IconVault.qml



            utils/format.js
            utils/model.js
            utils/couponutil.js

      RESOURCES

           theme/qmldir
           icons/qmldir

           #images
           images/logo.png
           images/placeholderImage.png
           images/empty.svg

           #icons
           icons/svg/home.svg
           icons/svg/home-outline.svg
           icons/svg/orders.svg
           icons/svg/orders-outline.svg
           icons/svg/category.svg
           icons/svg/category-outline.svg
           icons/svg/search-outline.svg
           icons/svg/add-image-outline.svg
           icons/svg/back-outline.svg
           icons/svg/settings.svg
           icons/svg/settings-outline.svg
           icons/svg/user.svg
           icons/svg/user-outline.svg
           icons/svg/edit.svg
           icons/svg/delete.svg
           icons/svg/delivery.svg
           icons/svg/take-away.svg
           icons/svg/dine-in.svg
           icons/svg/close.svg
           icons/svg/coupon.svg
           icons/svg/coupon-outline.svg




)

set_target_properties(appcashier PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appcashier
    PRIVATE Qt6::Quick
    Qt6::Sql
    Qt6::PrintSupport
    Qt6::Network
)

install(TARGETS appcashier
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})

