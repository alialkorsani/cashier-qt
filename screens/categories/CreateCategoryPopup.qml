import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Dialogs
import "../../theme"
import "../../icons"
import "../../components"

Rectangle {

    function onSubmit() {
        var category = {
            "name": categoryInput.text,
            "categoryColor": colorPicker.selectedColor,
            "image": fileDialog.currentFile
        }
        categories.addCategory(category)
    }
    color: Theme.bgcolor.paper
    anchors.fill: parent
    radius: 5
    Rectangle {
        id: root
        anchors.fill: parent
        anchors.margins: 10
        Rectangle {
            id: header
            height: 40
            Text {
                text: qsTr("Add category")
                font.pixelSize: 20
            }
        }
        Rectangle {
            width: parent.width
            anchors {
                top: header.bottom
            }
            id: body
            height: 100

            TextInput {
                id: categoryInput
                label: 'Name'
                placeholder: "Enter category name"
            }

            ColorPicker {
                id: colorPicker
                anchors {
                    top: categoryInput.bottom
                    topMargin: 10
                }
            }

            Rectangle {
                height: 80
                width: 80
                anchors {
                    top: colorPicker.bottom
                    topMargin: 10
                }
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
        }
        Rectangle {
            id: footer
            height: 32
            width: parent.width
            anchors {
                bottom: root.bottom
            }
            ButtonFilled {
                function onClicked() {
                    onSubmit()
                }
                anchors.right: footer.right
                text: "Add"
            }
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
