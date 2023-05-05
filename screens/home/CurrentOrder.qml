import QtQuick 2.15
import QtQuick.Layouts
import "../../theme"
import "../../components"
import CurrentOrderModel
import "../../icons"
import "../../utils/format.js" as Format
import "../../models"
import App.settings

Rectangle {
    property bool isUpdate
    property int index
    anchors.fill: parent
    anchors.margins: 10
    property string type: currentOrderList?.orderType || 0
    property real totalPrice: currentOrderList?.totalPrice || 0
    property string couponStatus: currentOrderList?.couponStatus

    ColumnLayout {
        width: parent.width
        height: parent.height
        spacing: 8

        RowLayout {
            ButtonFilled {
                text: "Print PDF"
                function onPressed() {

                    // printer.connectToPrinter("192.168.1.100", 9100)
                    printer.printText("مرحبا")
                    // printer.disconnectFromPrinter()
                }
            }
            Text {
                Layout.fillWidth: true
                text: "Coupon"
            }

            //            Text {

            //                text: Settings.activeCoupon
            //            }
            TextInput {

                width: 100
                text: currentOrderList.coupon
                onTextChanged: currentOrderList.coupon = text
            }
            Text {

                text: couponStatus
            }
        }
        RowLayout {

            Text {
                Layout.fillWidth: true
                text: "Current order"
            }
            Text {
                text: currentOrderList?.orderNumber
            }
        }
        Rectangle {
            Layout.preferredHeight: 5
        }
        ListView {
            Layout.preferredHeight: 40
            Layout.fillWidth: true
            spacing: 4
            clip: true
            model: OrderTypes {}
            orientation: ListView.Horizontal
            delegate: Rectangle {
                width: rowChild.width + 10
                height: 30
                color: type === model._id ? Theme.primary.extraLight : Theme.secondary.main
                radius: 20
                clip: true
                RowLayout {
                    id: rowChild
                    Rectangle {
                        Layout.preferredHeight: 30
                        Layout.preferredWidth: 30
                        Layout.alignment: Qt.AlignVCenter
                        anchors.leftMargin: 5
                        color: 'transparent'
                        Icon {
                            anchors.centerIn: parent
                            name: IconVault[model._id]
                        }
                    }

                    Text {
                        Layout.alignment: Qt.AlignVCenter
                        text: model.name
                        anchors.rightMargin: 5
                        color: type
                               === model._id ? Theme.primary.dark : Theme.secondary.contrastText
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        currentOrderList.orderType = model._id
                        currentOrderList.taxes = model.taxes
                    }
                }
            }
        }
        ListView {
            id: orderslist
            clip: true
            Layout.fillHeight: true
            Layout.fillWidth: true
            model: CurrentOrderModel {
                list: currentOrderList
            }
            spacing: 10
            delegate: OrderCard {
                height: childrenRect.height
                width: orderslist.width
            }
        }

        Rectangle {
            height: childrenRect.height
            Layout.fillWidth: true
            ColumnLayout {
                width: parent.width
                spacing: 10

                RowLayout {
                    Layout.fillWidth: true
                    Text {
                        Layout.fillWidth: true
                        color: Theme.text.secondary
                        text: "Subtotal"
                    }
                    Text {
                        color: Theme.text.secondary
                        text: currentOrderList.totalPrice
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    Text {
                        Layout.fillWidth: true
                        color: Theme.text.secondary
                        text: `discount (${currentOrderList.discount}%)`
                    }
                    Text {
                        color: Theme.text.secondary
                        text: -currentOrderList.totalPrice * (currentOrderList.discount / 100)
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    Text {
                        Layout.fillWidth: true
                        color: Theme.text.secondary
                        text: `taxs (${currentOrderList.taxes}%)`
                    }
                    Text {
                        color: Theme.text.secondary
                        text: qsTr("0")
                    }
                }
                Rectangle {
                    Layout.preferredHeight: 1
                    Layout.fillWidth: true
                    color: Theme.divider.light
                }
                RowLayout {
                    Layout.fillWidth: true
                    Text {
                        Layout.fillWidth: true

                        text: "Total"
                        font.bold: true
                    }
                    Text {

                        text: currentOrderList.totalPrice - currentOrderList.totalPrice
                              * (currentOrderList.discount / 100)
                    }
                }

                ButtonFilled {
                    disabled: orderslist.count ? false : true
                    Layout.fillWidth: true
                    text: "Order & Print bill"
                    function onPressed() {

                        if (isUpdate) {
                            currentOrderList.updateOrder(index)
                            goToOrders()
                        } else {
                            currentOrderList.insertOrder()
                        }
                    }
                }
            }
        }
    }
}
