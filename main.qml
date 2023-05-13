import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Controls.Universal
import "theme"
import "icons"
import "components"

ApplicationWindow {

    property int drawerWidth: 65
    property string activeScreen: '/home'

    property var routes: {
        "/home": {
            "id": '/home',
            "title": "Home",
            "icon": IconVault.homeOutline,
            "iconActive": IconVault.home,
            "route": 'qrc:/cashier/screens/home/Stack.qml'
        },
        "/categories": {
            "id": '/categories',
            "title": "Categories",
            "icon": IconVault.categoryOutline,
            "iconActive": IconVault.category,
            "route": 'qrc:/cashier/screens/categories/Stack.qml'
        },
        "/orders": {
            "id": '/orders',
            "title": "Orders",
            "icon": IconVault.ordersOutline,
            "iconActive": IconVault.orders,
            "route": 'qrc:/cashier/screens/orders/Stack.qml'
        },
        "/coupons": {
            "id": '/coupons',
            "title": "Coupons",
            "icon": IconVault.couponOutline,
            "iconActive": IconVault.coupon,
            "route": 'qrc:/cashier/screens/coupons/CouponsScreen.qml'
        }
    }
    property var otherRoutes: {
        "/settings": {
            "id": '/settings',
            "title": "Settings",
            "icon": IconVault.settingsOutline,
            "iconActive": IconVault.settings,
            "route": 'qrc:/cashier/screens/settings/Main.qml'
        },
        "/profile": {
            "id": '/profile',
            "title": "Profile",
            "icon": IconVault.userOutline,
            "iconActive": IconVault.user,
            "route": 'qrc:/cashier/screens/profile/profile.qml'
        }
    }

    width: 1000
    height: 600
    visible: true
    title: qsTr("Hello World")
    id: root
    Component.onCompleted: {

        for (var key in routes) {
            drawer.model.append(routes[key])
        }
        for (var key2 in otherRoutes) {
            drawerBottom.model.append(otherRoutes[key2])
        }
    }
    Loader {
        id: loader
        anchors {
            fill: parent
            leftMargin: accounts.currentUser.id !== undefined ? root.drawerWidth : 0
        }
        source: (!accounts.currentUser
                 || accounts.currentUser.id === undefined) ? 'qrc:/cashier/screens/login/login.qml' : (routes[activeScreen]?.route || 'qrc:/cashier/screens/login/login.qml')
    }

    Rectangle {
        visible: accounts.currentUser.id !== undefined
        id: drawerContainer
        anchors.topMargin: 10
        height: root.height
        width: root.drawerWidth
        color: Theme.bgcolor.paper

        Rectangle {

            id: logoContainer
            height: 50
            width: root.drawerWidth
            Image {

                id: logo
                source: "/resources/images/logo.png"
                fillMode: Image.PreserveAspectFit
                sourceSize.height: parent.height - 10
                anchors.centerIn: parent
            }
        }

        Rectangle {
            anchors.top: logoContainer.bottom
            width: root.drawerWidth
            height: root.height - logoContainer.height
            anchors.topMargin: 35
            GridView {
                property int buttonHeight: 36
                id: drawer
                height: parent.height
                cellHeight: drawer.buttonHeight
                cellWidth: 1
                model: ListModel {}
                delegate: DrawerRouterButton {
                    isActive: root.activeScreen === model.id
                    icon: root.activeScreen === model.id ? iconActive : model.icon
                }
            }
        }

        Rectangle {
            id: drawerFotter
            height: 100

            width: drawerWidth
            anchors.bottom: drawerContainer.bottom
            GridView {
                property int buttonHeight: 36
                id: drawerBottom
                height: parent.height
                cellHeight: drawerBottom.buttonHeight
                cellWidth: 1
                model: ListModel {}
                delegate: DrawerRouterButton {
                    isActive: root.activeScreen === model.id
                    icon: root.activeScreen === model.id ? iconActive : model.icon
                }
            }
        }
    }
}
