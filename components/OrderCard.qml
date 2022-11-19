import QtQuick
import QtQuick.Layouts

import "../theme"
import "../icons"

Rectangle {
    id: item

    ColumnLayout {
        width: parent.width
        spacing: 2
        RowLayout {
            Text {
                font.pixelSize: 14
                font.bold: Font.Bold
                text: model.name
                horizontalAlignment: Text.AlignLeft
                Layout.fillWidth: true
            }

            Rectangle {
                radius: 10
                Layout.preferredHeight: 20
                Layout.preferredWidth: 20
                color: Theme.secondary.main
                Icon {
                    anchors.centerIn: parent
                    height: 11
                    width: 11
                    name: IconVault.trash
                }

                MouseArea {
                    anchors.fill: parent
                    onPressed: {
                        currentOrderList.removeItemAt(index)
                        console.log(index)
                    }
                }
            }
        }

        TextEdit {
            id: textEdit
            Layout.fillWidth: true
            height: 50
            text: model.notes
            onEditingFinished: model.notes = text
            color: Theme.text.secondary
            property string placeholderText: "notes..."
            horizontalAlignment: TextInput.AlignLeft
            Text {
                text: textEdit.placeholderText
                color: Theme.text.secondary
                visible: !textEdit.text
            }
        }
        //        Text {
        //            font.pixelSize: 11
        //            color: Theme.text.secondary
        //            text: qsTr("text")
        //        }
        Text {
            font.bold: Font.Bold
            font.pixelSize: 10
            text: model.price
        }
        Rectangle {
            Layout.preferredHeight: 30
            Layout.fillWidth: true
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
        }
        Rectangle {
            Layout.preferredHeight: 1
            Layout.fillWidth: true
            color: Theme.divider.light
        }
    }
}
