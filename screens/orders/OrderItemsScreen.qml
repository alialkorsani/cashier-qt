import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import OrderItemsModel

import "../../theme"
import "../../icons"
import "../../components"
import "../../models"
import "../../utils/format.js" as Format
import "../../utils/model.js" as Model
import App.printer

Rectangle {

    id: router
    function goBack() {}
    property var order
    property int index

    color: Theme.bgcolor.main
    function onBackButtonPressed() {
        router.goBack()
    }
    function goToEditOrderScreen(order, index) {}
    OrderTypes {
        id: orderTypes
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
            title: "Order " + order?.id

            actions: ButtonFilled {
                function onPressed() {
                    contextMenu.x = header.childrenRect.width - contextMenu.width
                    contextMenu.y = actionsButton.y + 60
                    contextMenu.open()
                }

                id: actionsButton
                text: "Actions"
            }
            hasBackButton: true
            function onBackButtonPressed() {
                router.goBack()
            }
        }
        Menu {
            id: contextMenu
            background: ContextMenuBackground {}
            ContextMenuItem {
                value: "Print"
                function onItemPressed() {
                    Printer.print(order.id)
                }
            }
            ContextMenuItem {
                value: "Edit"
                function onItemPressed() {
                    goToEditOrderScreen(order, index)
                }
            }
            ContextMenuItem {
                value: "Cancel order"
                enabled: order.status === "served"
                function onItemPressed() {

                    var popupComponent = Qt.createComponent(
                                "../../components/ConfirmationMessage.qml")
                    var popup2 = popupComponent.createObject(router, {
                                                                 "title": "Cancel Order",
                                                                 "message": "Are you sure you want to cancel this order?",
                                                                 "buttonText": "Confirm"
                                                             })
                    popup2.open()
                    popup2.closed.connect(function () {
                        popup2.destroy(1)
                    })
                    popup2.confirm.connect(function () {

                        popup2.close()
                        orderList.cancelOrder(index)
                        router.goBack()
                    })

                    contextMenu.close()
                }
            }
        }

        ListView {
            clip: true
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: 500
            Layout.fillHeight: true
            id: gridView
            spacing: 2
            model: OrderItemsModel {
                list: orderItemsList
            }
            header: Row {
                spacing: 5
                height: childrenRect.height + 20
                width: gridView.width
                Rectangle {
                    width: childrenRect.width + 10
                    height: 30
                    color: Theme.primary.extraLight
                    radius: 20
                    clip: true
                    anchors.verticalCenter: parent.verticalCenter
                    Row {
                        width: childrenRect.width + 10
                        spacing: 2
                        Rectangle {
                            width: 30
                            height: 30
                            anchors.verticalCenter: parent.verticalCenter
                            color: 'transparent'
                            Icon {
                                anchors.centerIn: parent
                                name: IconVault['dineIn']
                            }
                        }

                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            text: Model.find(orderTypes, function (item) {
                                return item._id === order.orderType
                            }).name
                            color: Theme.primary.dark
                        }
                    }
                }
                Rectangle {
                    width: 30
                    height: 30
                    color: "transparent"
                }
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    text: Format.date(order.date)
                    font.pixelSize: 16
                    color: Theme.text.secondary
                }
                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 20
                    height: 16
                    color: "transparent"
                    Rectangle {
                        width: 1
                        height: parent.height
                        anchors.centerIn: parent
                        color: Theme.text.secondary
                    }
                }
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    text: Format.time(order.date)
                    font.pixelSize: 16
                    color: Theme.text.secondary
                }
            }
            delegate: Rectangle {
                radius: 5
                height: 60
                width: gridView.width
                color: Theme.bgcolor.paper
                RowLayout {
                    anchors.fill: parent
                    spacing: 2
                    anchors.rightMargin: 10
                    Image {
                        Layout.preferredHeight: 50
                        Layout.preferredWidth: 50

                        source: "qrc:/cashier/images/placeholderImage.png"
                        sourceSize.height: 50
                        sourceSize.width: 50
                        smooth: true
                        fillMode: Image.PreserveAspectCrop
                    }

                    Rectangle {
                        color: "transparent"
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                        ColumnLayout {
                            width: parent.width
                            spacing: 2
                            anchors.verticalCenter: parent.verticalCenter
                            Text {
                                Layout.fillWidth: true
                                font.pixelSize: 16
                                text: model.name
                            }

                            Text {
                                Layout.fillWidth: true
                                font.pixelSize: 12
                                color: Theme.primary.main
                                text: Format.toCurrency(model.price)
                            }
                            Text {
                                font.pixelSize: 12
                                text: model.notes
                                color: Theme.text.secondary
                            }
                        }
                    }
                    Rectangle {
                        Layout.preferredHeight: 40
                        Layout.preferredWidth: 40
                        color: Theme.bgcolor.main
                        radius: 5
                        Text {
                            anchors.centerIn: parent
                            font.pixelSize: 16
                            color: Theme.text.primary
                            text: model.count
                        }
                    }
                }
            }

            footer: Rectangle {
                height: childrenRect.height + 40
                width: gridView.width
                color: "transparent"
                Column {
                    spacing: 10

                    anchors.verticalCenter: parent.verticalCenter
                    anchors.right: parent.right
                    RowLayout {
                        spacing: 10

                        Text {
                            Layout.preferredWidth: 100
                            text: "Total"
                            font.pixelSize: 16
                            font.bold: Font.Bold
                            color: Theme.text.secondary
                        }
                        Text {
                            text: Format.toCurrency(order?.totalPrice)
                            color: Theme.primary.main
                            font.pixelSize: 16
                        }
                    }
                    RowLayout {
                        spacing: 10

                        Text {
                            Layout.preferredWidth: 100
                            text: "Discount"
                            font.pixelSize: 16
                            font.bold: Font.Bold
                            color: Theme.text.secondary
                        }
                        Text {

                            text: order.coupon
                        }
                        Text {
                            text: Format.toCurrency(order?.discount)
                            color: Theme.primary.main
                            font.pixelSize: 16
                        }
                    }
                }
            }
        }
    }
}
