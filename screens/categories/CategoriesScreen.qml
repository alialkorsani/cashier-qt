import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../components"

Rectangle {
    id: route
    function goToItemsScreen() {}
    Connections {
        target: categories
        function onListChanged() {
            console.log(categories.list[0].name)
        }
        function onAddCategorySuccess(category) {
            popup.close()
            gridView.model.append(category)
        }
    }

    anchors.fill: parent
    color: Theme.bgcolor.main

    Rectangle {
        id: root
        anchors {
            fill: parent
            leftMargin: 10
            rightMargin: 10
        }

        AppBar {
            id: header
            title: "Categories"
            hasSearch: true
            actions: ButtonFilled {
                function onClicked() {
                    popup.open()
                }

                id: addButton

                text: "Add Category"
            }
        }

        Rectangle {
            color: Theme.bgcolor.main
            width: root.width
            clip: true
            anchors {
                top: header.bottom
                bottom: root.bottom
            }
            GridView {
                Component.onCompleted: {
                    var list = categories.list
                    for (var i = 0; i < list.length; i++) {
                        gridView.model.append(list[i])
                        // console.log('item : ', list[i].image)
                    }
                }
                id: gridView
                cellWidth: width / 3
                cellHeight: 80
                anchors.fill: parent
                model: ListModel {}
                delegate: CategoryCard {
                    function onClicked(category) {
                        route.goToItemsScreen(category)
                    }
                }
            }
        }
    }

    Popup {
        background: Rectangle {
            anchors.fill: parent
            radius: 10
        }
        clip: true
        id: popup
        width: 400
        height: 300
        parent: Overlay.overlay
        x: Math.round((parent.width - width) / 2)
        y: Math.round((parent.height - height) / 2)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        contentItem: CreateCategoryPopup {}
    }
}
