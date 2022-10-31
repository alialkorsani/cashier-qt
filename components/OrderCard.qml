import QtQuick
import QtQuick.Layouts
import "../theme"
import "../icons"

Rectangle {
    id: item
    height: childrenRect.height
    width: parent.width
    property string image: "data:image/jpg;base64,"
    property string name
    property string price
    property string count

    ColumnLayout {
        width: parent.width
        RowLayout {

            spacing: 1
            Image {
                Layout.alignment: Qt.AlignTop
                sourceSize.height: 40
                sourceSize.width: 40
                smooth: true
                fillMode: Image.PreserveAspectCrop
                source: item.image === "data:image/jpg;base64," ? "qrc:/cashier/images/placeholderImage.png" : item.image
            }
            ColumnLayout {

                spacing: 2
                Text {
                    font.pixelSize: 12
                    font.bold: Font.Bold
                    text: item.name
                }
                Text {
                    font.pixelSize: 11
                    color: Theme.text.secondary
                    text: qsTr("text")
                }
                Text {
                    font.bold: Font.Bold
                    font.pixelSize: 10
                    text: item.price
                }
                Rectangle {
                    Layout.preferredHeight: 30
                    Layout.fillWidth: true
                    RowLayout {
                        anchors.centerIn: parent
                        width: parent.width
                        NumberButton {
                            value: item.count
                        }
                        Rectangle {
                            Layout.fillWidth: true
                        }
                        Rectangle {
                            radius: 10
                            Layout.preferredHeight: 15
                            Layout.preferredWidth: childrenRect.width + 15
                            color: Theme.secondary.main
                            Icon {
                                anchors.centerIn: parent
                                height: 11
                                width: 11
                                name: IconVault.edit
                            }
                        }
                    }
                }
                Rectangle {
                    Layout.preferredHeight: 1
                    Layout.fillWidth: true
                    color: Theme.divider.light
                }
            }
        }
    }
}
