import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../models"
import "../../components"
import "../../utils/format.js" as Format
import "../../utils/model.js" as Model
import "./components"

import OrderModel

Rectangle {
    id: router
    color: Theme.bgcolor.main
    function goToOrderItemsScreen(order, index) {}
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
            Layout.preferredHeight: 50
            Layout.fillWidth: true
            id: header
            title: "Orders"
            hasSearch: true
            //            actions: ButtonFilled {
            //                function onClicked() {
            //                    popup.open()
            //                }

            //                id: addButton

            //                text: "Add Category"
            //            }
        }

        FilterOptions {
            radius: 3
            Layout.fillWidth: true
            Layout.preferredHeight: 65
        }
        Rectangle {
            height: 40
            Layout.fillWidth: true
            color: '#EEEEEE'
            radius: 3

            RowLayout {
                anchors.fill: parent
                anchors.margins: 10
                Text {
                    Layout.preferredWidth: 100
                    text: "Invoice Id"
                }
                Rectangle {
                    Layout.preferredWidth: 1
                    color: "#BDBDBD"
                    height: 20
                }
                Text {
                    Layout.preferredWidth: 100
                    text: "Order Type"
                }
                Rectangle {
                    Layout.preferredWidth: 1
                    color: "#BDBDBD"
                    height: 20
                }
                Text {
                    Layout.preferredWidth: 150
                    text: "Time"
                }
                Rectangle {
                    Layout.preferredWidth: 1
                    color: "#BDBDBD"
                    height: 20
                }
                Text {
                    Layout.preferredWidth: 100
                    text: "Order Number"
                }
                Rectangle {
                    Layout.preferredWidth: 1
                    color: "#BDBDBD"
                    height: 20
                }
                Text {
                    Layout.preferredWidth: 100
                    text: "Total Price"
                }
                Rectangle {
                    Layout.preferredWidth: 1
                    color: "#BDBDBD"
                    height: 20
                }
                Text {
                    Layout.fillWidth: true
                    text: "Tax"
                }
            }
        }

        ListView {
            clip: true
            Layout.fillWidth: true
            Layout.fillHeight: true
            id: listView
            spacing: 5

            model: OrderModel {
                list: orderList
            }
            delegate: Rectangle {

                height: 40
                width: listView.width
                color: Theme.bgcolor.paper
                radius: 3

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 10
                    spacing: 10
                    Text {
                        Layout.preferredWidth: 100
                        text: model.id
                    }
                    Text {
                        Layout.preferredWidth: 100
                        text: Model.find(orderTypes, function (item) {
                            return item._id === model.orderType
                        }).name
                    }
                    Text {
                        Layout.preferredWidth: 150
                        text: Format.dateTime(model.date)
                    }
                    Text {
                        Layout.preferredWidth: 100
                        text: model.orderNumber
                    }

                    Text {
                        Layout.preferredWidth: 100
                        text: Format.toCurrency(model.totalPrice)
                    }
                    Text {
                        Layout.fillWidth: true
                        text: Format.toCurrency(model.taxes)
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        orderItemsList.orderId = model.id
                        goToOrderItemsScreen(model, index)
                    }
                }
            }
        }
    }
}
