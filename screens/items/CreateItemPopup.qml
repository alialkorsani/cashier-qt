import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../components"

Popup {
    id: popup
    property int _id
    property string name
    property string price
    property string image
    property int index
    property bool imageChanged: false
    property bool isUpdate: false
    background: Rectangle {
        anchors.fill: parent
        radius: 10
    }
    clip: true
    width: 400
    height: 360

    parent: Overlay.overlay
    x: Math.round((parent.width - width) / 2)
    y: Math.round((parent.height - height) / 2)
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    contentItem: Rectangle {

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
                    "name": itemNameInput.text,
                    "price": priceInput.text,
                    "image": image,
                    "imageChanged": imageChanged,
                    "isUpdate": isUpdate
                }
                if (isUpdate) {

                    item.id = _id
                    item.index = index
                }
                itemList.appendItem(item)
                popup.close()
            }

            ColumnLayout {
                anchors.left: parent.left
                anchors.right: parent.right
                spacing: 10
                RoundCloseButton {
                    Layout.alignment: Qt.AlignRight
                    function onPressed() {
                        popup.close()
                    }
                }
                RowLayout {
                    id: layout

                    spacing: 10

                    Layout.fillWidth: true
                    Text {

                        text: 'Add Item'
                        font.pixelSize: 20
                    }
                }
                TextInput {
                    Layout.preferredHeight: childrenRect.height
                    Layout.fillWidth: true
                    id: itemNameInput
                    label: 'Name'
                    text: name
                    placeholder: "Enter Item name"
                }
                TextInput {
                    Layout.preferredHeight: childrenRect.height
                    Layout.fillWidth: true
                    id: priceInput
                    label: 'Price'
                    text: price
                    placeholder: "Enter item price"
                    validator: IntValidator {
                        bottom: 1
                        top: 1000000000
                    }
                }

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
                            source: imageChanged ? image : "file://" + image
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
                    disabled: itemNameInput.text.length === 0
                              || priceInput.text.length === 0
                    Layout.fillWidth: true
                    function onPressed() {
                        root.onSubmit()
                    }

                    text: "Submit"
                }
            }
            FileDialog {
                id: fileDialog
                title: "Please choose a file"
                visible: false
                fileMode: FileDialog.OpenFile
                onAccepted: {
                    image = fileDialog.currentFile
                    imageChanged = true
                    console.log("You chose: " + fileDialog.currentFile)
                }
                onRejected: {
                    console.log("Canceled")
                    // Qt.quit()
                }
            }
        }
    }
}
