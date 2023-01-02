import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../models"
import "../../components"
import "../../utils/format.js" as Format
import "../../utils/model.js" as Model
import QtQuick.Controls

//import OrderModel
Rectangle {
    id: router
    color: Theme.bgcolor.main

    ColumnLayout {
        anchors {
            fill: parent
            leftMargin: 10
            rightMargin: 10
        }
        AppBar {
            Layout.fillWidth: true
            id: header
            title: "Settings"
            actions: ButtonFilled {
                function onClicked() {
                    popup.open()
                }

                id: saveButton

                text: "Save Changes"
            }
        }

        Flickable {
            contentHeight: listView.childrenRect.height
            clip: true
            Layout.fillWidth: true
            Layout.fillHeight: true
            Column {
                id: listView
                anchors.fill: parent
                spacing: 5
                Rectangle {
                    height: 40
                    width: listView.width
                    color: '#EEEEEE'
                    radius: 3
                    Text {
                        anchors.fill: parent
                        anchors.margins: 10
                        anchors.verticalCenter: parent.verticalCenter
                        text: "Orders"
                    }
                }
                SettingItem {
                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 10
                        spacing: 10
                        Text {
                            Layout.fillWidth: true
                            text: "Reset counter at"
                        }
                        TextField {
                            id: textEditTD
                            text: "03:00"
                            inputMask: "99:99"
                            inputMethodHints: Qt.ImhDigitsOnly
                            validator: RegularExpressionValidator {
                                regularExpression: /^([0-1\s]?[0-9\s]|2[0-3\s]):([0-5\s][0-9\s]):([0-5\s][0-9\s])$ /
                            }
                            color: Theme.text.primary
                            Layout.fillHeight: true
                            Layout.preferredHeight: 80
                            background: Rectangle {
                                color: "transparent"
                                border.color: Theme.divider.light
                                border.width: 2
                                radius: (width * 0.05)
                            }
                        }
                    }
                }
                Rectangle {
                    height: 40
                    width: listView.width
                    color: '#EEEEEE'
                    radius: 3
                    Text {
                        anchors.fill: parent
                        anchors.margins: 10
                        anchors.verticalCenter: parent.verticalCenter
                        text: "Taxes"
                    }
                }
                SettingItem {
                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 10
                        spacing: 10
                        Text {
                            Layout.fillWidth: true
                            text: "Dine in"
                        }
                        Text {
                            text: "20"
                        }
                    }
                }
                SettingItem {
                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 10
                        spacing: 10
                        Text {
                            Layout.fillWidth: true
                            text: "Take away"
                        }
                        Text {
                            text: "0"
                        }
                    }
                }
                SettingItem {
                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 10
                        spacing: 10
                        Text {
                            Layout.fillWidth: true
                            text: "Delivery"
                        }
                        Text {
                            text: "20"
                        }
                    }
                }
            }
        }
    }
}
