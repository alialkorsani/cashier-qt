import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import ItemModel
import CategoryModel

import "../../theme"
import "../../icons"
import "../../components"

Rectangle {

    id: router
    function goBack() {}
    property var category: ({
                                "id": "48",
                                "name": "pizza"
                            })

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
                    popup.open()
                }

                id: addButton

                text: "Add Item"
            }
            hasBackButton: true
            function onBackButtonPressed() {
                router.goBack()
            }
        }
        GridView {
            clip: true
            Layout.fillWidth: true
            Layout.fillHeight: true

            id: gridView
            cellWidth: width / 3
            cellHeight: 80
            model: ItemModel {
                list: itemList
            }
            delegate: ItemCard {
                _id: model.id
                name: model.name
                price: model.price
                itemColor: model.itemColor
                image: model.image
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
        height: 380

        parent: Overlay.overlay
        x: Math.round((parent.width - width) / 2)
        y: Math.round((parent.height - height) / 2)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        contentItem: CreateItemPopup {
            function onClose() {
                popup.close()
            }
        }
    }
}
