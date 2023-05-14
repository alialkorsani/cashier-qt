import QtQuick 2.15
import QtQuick.Layouts
import QtQuick.Controls 2.5
import Qt.labs.qmlmodels 1.0

import "../../theme"
import "../../icons"
import "../../components"

import CouponModel
import App.settings

Rectangle {
    id: router
    color: Theme.bgcolor.main
    property var contextMenuItem
    property int contextMenuIndex
    function goToItemsScreen() {}
    Rectangle {
        visible: (accounts.currentUser && accounts.currentUser.role !== "admin")
        anchors.fill: parent
        color: Theme.bgcolor.main
        Text {
            text: "You don't have permission to access this page"
            font.pixelSize: 20
            color: Theme.text.secondary
            anchors.centerIn: parent
        }
    }
    ColumnLayout {
        visible: (accounts.currentUser && accounts.currentUser.role === "admin")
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

                function onPressed() {
                    var popupComponent = Qt.createComponent(
                                "CreateCouponPopup.qml")
                    var popup2 = popupComponent.createObject(router)
                    popup2.open()
                    popup2.closed.connect(function () {
                        popup2.destroy(1)
                    })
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
                function onClicked() {// gridView.view.currentIndex = model.index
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
            TextEdit {
                id: textEdit
                visible: false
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
            value: "Copy"
            function onItemPressed() {
                textEdit.text = contextMenuItem.code
                textEdit.selectAll()
                textEdit.copy()
            }
        }
        ContextMenuItem {
            value: "Edit"
            function onItemPressed() {

                var popupComponent = Qt.createComponent("CreateCouponPopup.qml")
                var popup2 = popupComponent.createObject(router)
                popup2._id = contextMenuItem.id
                popup2.isUpdate = true
                popup2.index = contextMenuIndex
                popup2.title = contextMenuItem.title
                popup2.code = contextMenuItem.code
                popup2.off = contextMenuItem.off
                popup2.fromDate = Date.fromLocaleString(
                            Qt.locale(), contextMenuItem.fromDate, "yyyy-MM-dd")
                popup2.toDate = Date.fromLocaleString(Qt.locale(),
                                                      contextMenuItem.toDate,
                                                      "yyyy-MM-dd")
                popup2.open()
                popup2.closed.connect(function () {
                    popup2.destroy(1)
                })
                contextMenu.close()
            }
        }
        ContextMenuItem {
            value: "Set As Active"
            function onItemPressed() {
                Settings.activeCoupon = contextMenuItem.code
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
