import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../models"

import "components"
import "../../utils/format.js" as Format
import "../../utils/model.js" as Model
import QtQuick.Controls
import App.settings
import QtQuick.Dialogs
import "../../components"

//import OrderModel
Rectangle {
    id: router
    color: Theme.bgcolor.main
    height: 500
    width: 500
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
            title: "Settings"
            actions: ButtonFilled {
                function onPressed() {

                    const newSettings = {
                        "dayEndsAt": dayEndsAt.text,
                        "dineInTaxes": dineInTaxes.text,
                        "takeAwayTaxes": takeAwayTaxes.text,
                        "deliveryTaxes": deliveryTaxes.text
                    }
                    Settings.saveSettings(newSettings)
                }

                id: saveButton

                text: "Save Changes"
            }
        }
        Rectangle {
            Layout.fillHeight: true
            Layout.fillWidth: true
            color: "transparent"
            Flickable {
                contentHeight: listView.childrenRect.height
                clip: true
                width: parent.width
                height: parent.height
                Column {
                    id: listView
                    width: 400
                    anchors.centerIn: parent
                    spacing: 5
                    Rectangle {
                        height: 40
                        width: listView.width
                        color: 'transparent'

                        Text {
                            anchors.fill: parent
                            anchors.margins: 10
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Orders"
                            font.pixelSize: 16
                            font.bold: true
                            color: Theme.text.placeHolder
                        }
                    }
                    SettingItem {
                        RowLayout {
                            anchors.fill: parent
                            spacing: 10
                            anchors.margins: 5
                            Text {
                                Layout.fillWidth: true
                                text: "Day ends at"
                                padding: 5
                            }
                            TextField {
                                id: dayEndsAt
                                text: Settings.dayEndsAt
                                inputMask: "99:99"

                                inputMethodHints: Qt.ImhDigitsOnly
                                validator: RegularExpressionValidator {
                                    regularExpression: /^([0-1\s]?[0-9\s]|2[0-3\s]):([0-5\s][0-9\s]):([0-5\s][0-9\s])$ /
                                }
                                color: Theme.text.primary
                                verticalAlignment: Qt.AlignCenter
                                Layout.fillHeight: true
                                Layout.preferredWidth: 50
                                background: Rectangle {
                                    color: Theme.divider.light
                                    radius: 5
                                }
                            }
                        }
                    }
                    Rectangle {
                        height: 40
                        width: listView.width
                        color: 'transparent'

                        Text {
                            anchors.fill: parent
                            anchors.margins: 10
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Taxes"
                            font.pixelSize: 16
                            font.bold: true
                            color: Theme.text.placeHolder
                        }
                    }
                    SettingItem {
                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 5
                            spacing: 10
                            Text {
                                padding: 5
                                Layout.fillWidth: true
                                text: "Dine in"
                            }
                            PercentageInput {
                                id: dineInTaxes
                                text: Settings.dineInTaxes
                                Layout.fillHeight: true
                                Layout.preferredWidth: 50
                            }
                        }
                    }
                    SettingItem {
                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 5
                            spacing: 10
                            Text {
                                padding: 5
                                Layout.fillWidth: true
                                text: "Take away"
                            }
                            PercentageInput {
                                id: takeAwayTaxes
                                text: Settings.takeAwayTaxes
                                Layout.fillHeight: true
                                Layout.preferredWidth: 50
                            }
                        }
                    }
                    SettingItem {
                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 5
                            spacing: 10
                            Text {
                                padding: 5
                                Layout.fillWidth: true
                                text: "Delivery"
                            }
                            PercentageInput {
                                id: deliveryTaxes
                                text: Settings.deliveryTaxes
                                Layout.fillHeight: true
                                Layout.preferredWidth: 50
                            }
                        }
                    }
                    SettingItem {
                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 5
                            spacing: 10
                            Text {
                                padding: 5
                                Layout.fillWidth: true
                                text: "Database"
                            }
                            ButtonFilled {
                                text: "Select"
                                function onPressed() {
                                    databasePickerDialog.open()
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    FileDialog {
        id: databasePickerDialog
        nameFilters: ["DataBase files (*.db)"]
        onAccepted: {
            console.log(selectedFile)
            database.setDatabaseUrl(selectedFile.toString().replace("file://",
                                                                    ""))
        }
    }
}
