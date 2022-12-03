import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import OrderItemsModel

import "../../theme"
import "../../icons"
import "../../components"
import "../../utils/format.js" as Format

Rectangle {

    id: router
    function goBack() {}
    property var order

    color: Theme.bgcolor.main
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
            title: "Order " + router.order?.id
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
                text: "New Item"
            }
            hasBackButton: true
            function onBackButtonPressed() {
                router.goBack()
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
            header: Rectangle {
                height: childrenRect.height + 20
                width: gridView.width
                color: "transparent"

                Row {

                    spacing: 2
                    Text {
                        text: "Order Date "
                        font.pixelSize: 16
                    }
                    Text {
                        text: Qt.formatDate(order.date, "dd.MM.yyyy")
                        font.pixelSize: 16
                        color: Theme.text.secondary
                    }

                    Rectangle {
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
                        text: Qt.formatDateTime(order.date, "hh:mm ap")
                        font.pixelSize: 16
                        color: Theme.text.secondary
                    }
                }
            }
            delegate: Rectangle {
                radius: 5
                clip: true
                height: 70
                width: gridView.width - 4
                color: Theme.bgcolor.paper
                RowLayout {
                    anchors.fill: parent
                    spacing: 2
                    Rectangle {
                        Layout.fillHeight: true
                        Layout.preferredWidth: 70
                        Image {
                            anchors.centerIn: parent
                            source: "qrc:/cashier/images/placeholderImage.png"
                            sourceSize.height: 70
                            sourceSize.width: 70
                            smooth: true
                            fillMode: Image.PreserveAspectCrop
                        }
                    }
                    Rectangle {
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                        ColumnLayout {
                            spacing: 2
                            anchors.verticalCenter: parent.verticalCenter
                            Text {
                                font.pixelSize: 16
                                text: model.name
                            }
                            Text {
                                font.pixelSize: 12
                                text: model.notes
                                color: Theme.text.secondary
                            }
                            Text {
                                font.pixelSize: 16
                                color: Theme.primary.main
                                text: Format.toCurrency(model.price)
                            }
                        }
                    }
                    Rectangle {
                        Layout.preferredWidth: 50
                        Layout.fillHeight: true
                        Text {
                            font.pixelSize: 16
                            anchors.centerIn: parent
                            color: Theme.text.primary
                            text: model.count
                        }
                    }
                }
            }
        }
    }
}
