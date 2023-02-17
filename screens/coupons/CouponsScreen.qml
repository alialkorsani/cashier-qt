import QtQuick 2.15
import QtQuick.Layouts
import QtQuick.Controls 2.5
import "../../theme"
import "../../icons"
import "../../components"

import CouponModel

Rectangle {
    id: router
    color: Theme.bgcolor.main
    property var contextMenuItem
    property int contextMenuIndex
    function goToItemsScreen() {}

    ColumnLayout {
        anchors {
            fill: parent
            leftMargin: 10
            rightMargin: 10
        }
        AppBar {

            Layout.fillWidth: true
            id: header
            title: "Coupons"
            hasSearch: true
            actions: ButtonFilled {

                function onPressed() {//                    var popupComponent = Qt.createComponent(
                    //                                "CreateCategoryPopup.qml")
                    //                    var popup2 = popupComponent.createObject(router)
                    //                    popup2.open()
                    //                    popup2.closed.connect(function () {
                    //                        popup2.destroy(1)
                    //                    })
                }
                id: addButton
                text: "Create"
            }
        }

        EmptyState {
            visible: gridView.count === 0
            title: "No Coupon found"
            subtitle: "Click 'Create' to add new coupon"
        }
        GridView {
            clip: true
            Layout.fillWidth: true
            Layout.fillHeight: true
            id: gridView
            cellWidth: width / 4
            cellHeight: 60
            model: CouponModel {
                list: couponList
            }
            delegate: CouponCard {
                id: item
                bgcolor: contextMenuItem?.id
                         === model.id ? Theme.action.active : Theme.bgcolor.paper
                function onClicked() {//                    itemList.categoryId = model.id
                    //                    router.goToItemsScreen(model)
                }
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
                var popupComponent = Qt.createComponent(
                            "CreateCategoryPopup.qml")
                var popup2 = popupComponent.createObject(router)
                popup2._id = contextMenuItem.id
                popup2.isUpdate = true
                popup2.index = contextMenuIndex
                popup2.name = contextMenuItem.name
                popup2.image = contextMenuItem.image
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
                    categoryList.removeItem(contextMenuIndex)
                    popup2.close()
                })

                contextMenu.close()
            }
        }
    }
}
