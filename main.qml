import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Controls.Universal
import "theme"
import "icons"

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
            "icon": IconVault.categoryOutline,
            "iconActive": IconVault.category,
            "route": 'qrc:/cashier/screens/orders/Stack.qml'
        }
    }

    width: 1000
    height: 600
    visible: true
    title: qsTr("Hello World")
    id: root
    Component.onCompleted: {

        for (var key in routes) {
            console.log(key)
            drawer.model.append(routes[key])
        }
    }

    Loader {
        id: loader
        anchors {
            fill: parent
            leftMargin: root.drawerWidth
        }
        source: routes[activeScreen].route
    }

    Rectangle {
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
                source: "qrc:/cashier/images/logo.png"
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
                delegate: Rectangle {
                    width: root.drawerWidth
                    height: drawer.cellHeight

                    Icon {
                        id: routeIcon
                        name: root.activeScreen === id ? iconActive : icon
                        size: drawer.buttonHeight / 2
                        anchors.centerIn: parent
                    }
                    Rectangle {
                        id: indicator
                        height: drawer.buttonHeight / 2
                        width: 2
                        color: root.activeScreen === id ? Theme.primary.main : "transparent"
                        anchors.right: parent.right
                        anchors.baseline: routeIcon.baseline
                    }

                    MouseArea {
                        anchors.fill: parent
                        onPressed: {
                            root.activeScreen = id
                            loader.source = route
                        }
                    }
                }
            }
        }

        Rectangle {
            id: drawerFotter
            height: 100
            width: drawerWidth
            anchors.bottom: drawerContainer.bottom
            Column {
                Rectangle {

                    height: drawer.buttonHeight
                    width: root.drawerWidth
                    Icon {
                        name: IconVault.settingsOutline
                        size: drawer.buttonHeight / 2
                        anchors.centerIn: parent
                    }
                }

                Rectangle {

                    height: drawer.buttonHeight
                    width: root.drawerWidth
                    Icon {
                        name: IconVault.userOutline
                        size: drawer.buttonHeight / 2
                        anchors.centerIn: parent
                    }
                }
            }
        }
    }
}
