import QtQuick
import QtQuick.Layouts
import "../theme"
import "../icons"

Rectangle {
    id: item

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
                source: model.image === "data:image/jpg;base64," ? "qrc:/cashier/images/placeholderImage.png" : model.image
            }
            ColumnLayout {

                spacing: 2
                Text {
                    font.pixelSize: 12
                    font.bold: Font.Bold
                    text: model.name
                }
                Text {
                    font.pixelSize: 11
                    color: Theme.text.secondary
                    text: qsTr("text")
                }
                Text {
                    font.bold: Font.Bold
                    font.pixelSize: 10
                    text: model.price
                }
                Rectangle {
                    Layout.preferredHeight: 30
                    Layout.fillWidth: true
                    RowLayout {
                        anchors.centerIn: parent
                        width: parent.width
                        NumberButton {
                            value: model.count
                            function onIncrease() {
                                model.count++
                                console.log(model.count)
                            }
                            function onDescrease() {
                                if (model.count > 1) {
                                    model.count--
                                    console.log(model.count)
                                }
                            }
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
