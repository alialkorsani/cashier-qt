import QtQuick 2.15
import QtQuick.Dialogs
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../components"

Rectangle {
    property var category
    function onClose() {

        popup.close()
    }

    id: page
    color: Theme.bgcolor.paper
    anchors.fill: parent
    radius: 5
    height: childrenRect.height

    Rectangle {
        anchors.fill: parent
        anchors.margins: 10
        id: root

        function onSubmit() {//            var category = {
            //                "name": categoryInput.text,
            //                "itemColor": colorPicker.selectedColor,
            //                "image": fileDialog.currentFile
            //            }
            //            categoryList.appendItem(category)
            //            onClose()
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
                    text: item ? "Edit Category" : 'Add Category'
                    font.pixelSize: 20
                }
            }

            TextInput {

                Layout.preferredHeight: childrenRect.height
                Layout.fillWidth: true
                id: categoryInput
                label: 'Name'
                text: category?.name
                placeholder: "Enter category name"
            }

            //            ColorPicker {
            //                Layout.fillWidth: true
            //                Layout.preferredHeight: childrenRect.height
            //                id: colorPicker
            //}
            Rectangle {
                height: 100
                Layout.fillWidth: true
                color: Theme.bgcolor.main
                radius: 5
                Rectangle {
                    height: 80
                    width: 80
                    radius: 5
                    anchors.centerIn: parent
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
                }
                MouseArea {
                    anchors.fill: parent
                    onPressed: {
                        fileDialog.open()
                    }
                }
            }

            ButtonFilled {
                Layout.fillWidth: true
                function onPressed() {
                    root.onSubmit()
                }

                text: "Submit"
            }
        }
    }

    FileDialog {
        id: fileDialog
        title: "Please choose a file"
        visible: false
        fileMode: FileDialog.OpenFile
        currentFile: category?.image
        onAccepted: {
            category.image = fileDialog.currentFile
            console.log("You chose: " + fileDialog.currentFile)
        }
        onRejected: {
            console.log("Canceled")
            // Qt.quit()
        }
    }
}
