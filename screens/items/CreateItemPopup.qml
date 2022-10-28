import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../components"

Rectangle {
    function onClose() {}
    color: Theme.bgcolor.paper
    anchors.fill: parent
    radius: 5
    height: childrenRect.height
    Rectangle {
        anchors.fill: parent
        anchors.margins: 10
        id: root

        function onSubmit() {
            var item = {
                "name": categoryInput.text,
                "itemColor": colorPicker.selectedColor,
                "price": priceInput.text,
                "image": fileDialog.currentFile
            }
            itemList.appendItem(item)
            onClose()
        }

        ColumnLayout {
            anchors.left: parent.left
            anchors.right: parent.right
            spacing: 10
            RowLayout {
                id: layout

                spacing: 10
                Layout.preferredHeight: 50
                Layout.fillWidth: true
                Text {

                    text: 'Add Item'
                    font.pixelSize: 20
                }
            }
            TextInput {
                Layout.preferredHeight: childrenRect.height
                Layout.fillWidth: true
                id: categoryInput
                label: 'Name'
                placeholder: "Enter Item name"
            }
            TextInput {
                Layout.preferredHeight: childrenRect.height
                Layout.fillWidth: true
                id: priceInput
                label: 'Price'
                placeholder: "Enter item price"
                validator: IntValidator {
                    bottom: 1
                    top: 1000000000
                }
            }

            ColorPicker {
                Layout.fillWidth: true
                Layout.preferredHeight: childrenRect.height
                id: colorPicker
            }
            Rectangle {
                height: 80
                width: 80

                color: Theme.bgcolor.main

                radius: 5
                Icon {
                    name: IconVault.addImageOutline
                    anchors.centerIn: parent
                    size: 22
                }
                Image {
                    source: fileDialog.currentFile
                    anchors.fill: parent
                    fillMode: Image.PreserveAspectCrop
                }
                MouseArea {
                    anchors.fill: parent
                    onPressed: {
                        fileDialog.open()
                    }
                }
            }
            ButtonFilled {
                Layout.alignment: Qt.AlignRight
                function onClicked() {
                    root.onSubmit()
                }

                text: "Add"
            }
        }
        FileDialog {
            id: fileDialog
            title: "Please choose a file"
            visible: false
            fileMode: FileDialog.OpenFile
            onAccepted: {
                console.log("You chose: " + fileDialog.currentFile)
            }
            onRejected: {
                console.log("Canceled")
                // Qt.quit()
            }
        }
    }
}
