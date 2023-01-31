import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import ItemModel
import CategoryModel

import "../../theme"
import "../../icons"
import "../../components"
import "../../utils/format.js" as Format

Rectangle {

    id: router
    function goBack() {}
    property var category
    property var contextMenuItem
    property int contextMenuIndex

    color: Theme.bgcolor.main
    function goToItemsScreen() {}
    function onBackButtonPressed() {
        router.goBack()
    }

    ColumnLayout {
        anchors {
            fill: parent
            leftMargin: 10
            rightMargin: 10
        }
        AppBar {
            Layout.fillWidth: true
            id: header
            title: router.category.name
            hasSearch: true
            actions: ButtonFilled {
                function onPressed() {
                    var popupComponent = Qt.createComponent(
                                "CreateItemPopup.qml")
                    var popup2 = popupComponent.createObject(router)
                    popup2.open()
                    popup2.closed.connect(function () {
                        popup2.destroy(1)
                    })
                }

                id: addButton
                text: "Create"
            }
            hasBackButton: true
            function onBackButtonPressed() {
                router.goBack()
            }
        }
        EmptyState {
            visible: gridView.count === 0
            title: "No items found"
            subtitle: "Click 'Create' to add new item"
        }
        GridView {
            clip: true
            Layout.fillWidth: true
            Layout.fillHeight: true

            id: gridView
            cellWidth: width / 3
            cellHeight: 70
            model: ItemModel {
                list: itemList
            }
            delegate: ItemCard {
                _id: model.id
                name: model.name
                price: Format.toCurrency(model.price)
                image: model.image
                bgcolor: contextMenuItem?.id
                         === model.id ? Theme.action.active : Theme.bgcolor.paper

                function onRightClicked() {
                    contextMenuItem = model
                    contextMenuIndex = index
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
                contextMenuItem = null
            }
        }
        background: ContextMenuBackground {}
        ContextMenuItem {
            value: "Edit"
            function onItemPressed() {
                var popupComponent = Qt.createComponent("CreateItemPopup.qml")
                var popup2 = popupComponent.createObject(router)
                popup2.isUpdate = true
                popup2._id = contextMenuItem.id
                popup2.index = contextMenuIndex
                popup2.name = contextMenuItem.name
                popup2.image = contextMenuItem.image
                popup2.price = contextMenuItem.price
                popup2.open()
                popup2.closed.connect(function () {
                    popup2.destroy(1)
                })
                contextMenu.close()
            }
        }
        ContextMenuItem {
            value: "Delete"
            function onItemPressed() {
                var popupComponent = Qt.createComponent(
                            "../../components/ConfirmationMessage.qml")
                var popup2 = popupComponent.createObject(router)
                popup2.open()
                popup2.closed.connect(function () {
                    popup2.destroy(1)
                })
                popup2.confirm.connect(function () {
                    console.log(contextMenuIndex)
                    itemList.removeItem(contextMenuIndex)
                    popup2.close()
                })

                contextMenu.close()
            }
        }
    }
}
