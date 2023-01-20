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
    width: parent.width
    height: parent.height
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

            Row {
                id: thead
                anchors.fill: parent
                anchors.margins: 10
                TableHead {
                    text: "Invoice Id"
                }

                TableHead {
                    text: "Order Type"
                }

                TableHead {
                    width: 155
                    text: "Date and Time"
                }

                TableHead {
                    text: "Queue"
                }

                TableHead {
                    text: "Total Price"
                }

                TableHead {
                    width: 100
                    text: "Tax"
                }
                TableHead {
                    hasBorder: false
                    text: "Status"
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

                Row {
                    anchors.fill: parent
                    anchors.margins: 10
                    spacing: 1
                    TableData {
                        width: thead.children[0].width
                        text: model.id
                    }
                    TableData {
                        width: thead.children[1].width
                        text: Model.find(orderTypes, function (item) {
                            return item._id === model.orderType
                        }).name
                    }
                    TableData {
                        width: thead.children[2].width
                        text: Format.dateTime(model.date)
                    }
                    TableData {
                        width: thead.children[3].width
                        text: model.orderNumber
                    }

                    TableData {
                        width: thead.children[4].width
                        text: Format.toCurrency(model.totalPrice)
                    }
                    TableData {
                        width: thead.children[5].width
                        text: Format.toCurrency(model.taxes)
                    }
                    TableData {
                        width: thead.children[6].width
                        text: model.status
                        color: model.status === "served" ? "green" : "red"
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
