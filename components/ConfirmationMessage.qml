import QtQuick 2.15
import QtQuick.Dialogs
import QtQuick.Controls 2.5
import QtQuick.Layouts
import "../theme"
import "../icons"
import "../components"

Popup {
    id: popup
    signal confirm
    property string title: "Delete Confirmation"
    property string message: "Are you sure you want to delete this item?"
    property string buttonText: "Delete"
    background: Rectangle {
        anchors.fill: parent
        radius: 10
    }
    clip: true
    width: 400
    height: 130
    parent: Overlay.overlay
    x: Math.round((parent.width - width) / 2)
    y: Math.round((parent.height - height) / 2)
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    contentItem: Rectangle {
        id: page
        color: Theme.bgcolor.paper
        anchors.fill: parent
        radius: 5
        height: childrenRect.height
        Rectangle {
            anchors.fill: parent
            anchors.margins: 10
            id: root
            function onSubmit() {
                popup.close()
            }

            ColumnLayout {
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.right: parent.right
                spacing: 10
                Text {
                    text: title
                    font.pixelSize: 20
                }

                Text {
                    text: message
                }

                ButtonFilled {
                    Layout.alignment: Qt.AlignRight
                    function onPressed() {
                        confirm()
                    }
                    text: buttonText
                }
            }
        }
    }
}
