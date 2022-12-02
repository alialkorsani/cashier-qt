import QtQuick 2.15
import QtQuick.Layouts
import "../../theme"
import "../../components"
import CurrentOrderModel
import "../../icons"
import "../../utils/format.js" as Format

Rectangle {
    anchors.fill: parent
    anchors.margins: 10
    property string type: currentOrderList?.orderType || 0
    property real totalPrice: currentOrderList?.totalPrice || 0

    ColumnLayout {
        width: parent.width
        height: parent.height
        spacing: 8
        RowLayout {
            Text {
                Layout.fillWidth: true
                color: Theme.text.secondary
                text: "Current order"
            }
            Text {
                color: Theme.text.secondary
                text: "Table"
            }
        }
        RowLayout {

            Text {
                Layout.fillWidth: true
                text: currentOrderList.orderNumber
            }
            Text {

                text: "T1"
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
            model: ListModel {
                ListElement {
                    _id: "dineIn"
                    name: "Dine in"
                }
                ListElement {
                    _id: "takeAway"
                    name: "Take away"
                }
                ListElement {
                    _id: "delivery"
                    name: "Delivery"
                }
            }
            orientation: ListView.Horizontal
            delegate: Rectangle {
                width: rowChild.width + 10
                height: 30
                color: type === model.name ? Theme.primary.light : Theme.secondary.main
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
                    //                    Image {
                    //                        anchors.leftMargin: 5
                    //                        Layout.alignment: Qt.AlignVCenter
                    //                        source: "qrc:/cashier/images/placeholderImage.png"
                    //                        Layout.preferredHeight: 30
                    //                        Layout.preferredWidth: 30
                    //                        fillMode: Image.PreserveAspectCrop
                    //                    }
                    Text {
                        Layout.alignment: Qt.AlignVCenter
                        text: model.name
                        anchors.rightMargin: 5
                        color: type
                               === model.name ? Theme.primary.dark : Theme.secondary.contrastText
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        currentOrderList.orderType = model.name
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
                        text: `Items ( ${orderslist.count} )`
                    }
                    Text {

                        text: Format.toCurrency(totalPrice)
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    Text {
                        Layout.fillWidth: true
                        color: Theme.text.secondary
                        text: "taxs (0%)"
                    }
                    Text {

                        text: qsTr("0")
                    }
                }

                Rectangle {
                    Layout.preferredHeight: 1
                    Layout.fillWidth: true
                    color: Theme.divider.light
                }

                ButtonFilled {

                    Layout.fillWidth: true
                    text: "Order & Print bill"
                    function onPressed() {
                        currentOrderList.submitOrder()
                    }
                }
            }
        }
    }
}
