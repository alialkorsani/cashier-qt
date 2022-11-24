import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import Qt5Compat.GraphicalEffects
import "../../theme"
import "../../icons"
import "../../components"
import CategoryModel

Rectangle {
    id: router
    color: Theme.bgcolor.main
    property var contextMenuItem: {

    }

    function goToItemsScreen() {}

    //    Connections {
    //        target: categories
    //        function onListChanged() {}
    //        function onAddCategorySuccess(category) {
    //            popup.close()
    //            gridView.model.append(category)
    //        }
    //    }
    //    Connections {
    //        target: items
    //    }
    ColumnLayout {
        anchors {
            fill: parent
            leftMargin: 10
            rightMargin: 10
        }
        AppBar {

            Layout.fillWidth: true
            id: header
            title: "Categories"
            hasSearch: true
            actions: ButtonFilled {
                function onPressed() {
                    contextMenuItem = {
                        "name": "",
                        "image": ""
                    }
                    popup.open()
                }

                id: addButton

                text: "Add Category"
            }
        }
        GridView {
            clip: true
            Layout.fillWidth: true
            Layout.fillHeight: true

            id: gridView
            cellWidth: width / 4
            cellHeight: 60
            model: CategoryModel {
                list: categoryList
            }
            delegate: CategoryCard {

                _id: model.id
                name: model.name
                image: model.image
                bgcolor: contextMenuItem?.id
                         === model.id ? Theme.action.active : Theme.bgcolor.paper
                function onClicked() {
                    itemList.categoryId = model.id
                    router.goToItemsScreen(model)
                }
                function onRightClicked() {
                    contextMenuItem = model
                    contextMenu.popup()
                }
                function onEntered() {
                    if (!contextMenu.visible) {
                        item.color = Theme.action.hover
                    }
                }
                function onExited() {
                    if (!contextMenu.visible) {

                        item.color = Theme.bgcolor.paper
                    }
                }
            }
        }
    }
    Menu {
        id: contextMenu
        onVisibleChanged: function () {
            if (!contextMenu.visible) {
                contextMenuItem = {}
            }
        }
        background: Rectangle {
            id: contextMenuContainer
            color: Theme.bgcolor.paper
            radius: 5
            implicitWidth: 150
            implicitHeight: 50
            layer.enabled: true
            layer.effect: DropShadow {
                anchors.fill: contextMenuContainer
                horizontalOffset: 1
                verticalOffset: 1
                radius: 4
                color: "#2E000000"
                samples: 9
                source: contextMenuContainer
            }
        }

        MenuItem {
            contentItem: Text {
                color: parent.hovered ? Theme.primary.contrastText : Theme.text.primary
                text: "Edit"
            }
            background: Rectangle {
                color: parent.hovered ? Theme.primary.main : "transparent"
                radius: 5
            }
            onPressed: {
                contextMenu.close()
                popup.open()
            }
        }
        MenuItem {
            contentItem: Text {
                color: parent.hovered ? Theme.primary.contrastText : Theme.text.primary
                text: "Delete"
            }
            background: Rectangle {
                color: parent.hovered ? Theme.primary.main : "transparent"
                radius: 5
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
        height: 320

        parent: Overlay.overlay
        x: Math.round((parent.width - width) / 2)
        y: Math.round((parent.height - height) / 2)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        contentItem: CreateCategoryPopup {
            category: contextMenuItem
        }
    }
}
