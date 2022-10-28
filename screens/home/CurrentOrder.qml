import QtQuick 2.15
import QtQuick.Layouts
import "../../theme"
import "../../components"

Rectangle {
    anchors.fill: parent
    anchors.margins: 10
    property string type: "Dine in"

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
                text: "order"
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
                    name: "Dine in"
                }
                ListElement {
                    name: "Take away"
                }
                ListElement {
                    name: "Delivery"
                }
            }
            orientation: ListView.Horizontal
            delegate: Rectangle {
                width: childrenRect.width + 10
                height: 30
                color: type === model.name ? Theme.primary.light : Theme.secondary.main
                radius: 20
                clip: true

                RowLayout {

                    Image {
                        anchors.leftMargin: 5
                        Layout.alignment: Qt.AlignVCenter
                        source: "qrc:/cashier/images/placeholderImage.png"
                        Layout.preferredHeight: 30
                        Layout.preferredWidth: 30
                        fillMode: Image.PreserveAspectCrop
                    }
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

                        type = model.name
                    }
                }
            }
        }
        ListView {
            id: orderslist
            clip: true
            Layout.fillHeight: true
            Layout.fillWidth: true
            model: 100
            spacing: 10
            delegate: Rectangle {
                height: 100
                width: orderslist.width

                color: Theme.bgcolor.main
                Text {
                    anchors.centerIn: parent
                    text: qsTr("text")
                }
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
                        text: "Items (0)"
                    }
                    Text {

                        text: qsTr("0")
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
                }
            }
        }
    }
}
