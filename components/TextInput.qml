import QtQuick
import QtQuick.Controls
import "../icons"
import "../theme"

Rectangle {
    id: root
    property color bgcolor: Theme.bgcolor.main
    property string placeholder: ''
    property string icon: ''
    property string label: ''
    property alias text: textField.text
    property alias validator: textField.validator
    property string tail
    property bool enabled: true
    property bool isPassword: false

    width: parent.width
    height: 32
    Text {
        opacity: 0.8
        visible: label !== ''
        id: labelComponent
        text: qsTr(label)
        font.pixelSize: 12
        height: label === '' ? 0 : 20
    }

    Rectangle {
        width: parent.width
        height: 32
        color: bgcolor
        radius: 5
        anchors {
            top: labelComponent.bottom
            left: parent.left
            right: parent.right
        }

        Rectangle {
            id: container
            color: 'transparent'

            anchors {
                margins: 5
                fill: parent
            }

            Icon {
                id: iconLeft
                visible: icon !== ''
                name: icon
            }
            TextField {
                enabled: root.enabled
                id: textField
                anchors {
                    left: iconLeft.right
                    right: container.right
                }

                selectByMouse: true
                echoMode: root.isPassword ? TextField.Password : TextField.Normal
                color: enabled ? Theme.text.primary : Theme.text.secondary
                placeholderTextColor: Theme.text.placeHolder
                placeholderText: qsTr(placeholder)
                background: Rectangle {
                    // implicitWidth: parent.width
                    color: 'transparent'
                }

                Text {
                    visible: tail ? true : false
                    anchors.right: parent.right
                    verticalAlignment: Text.verticalAlignment
                    anchors.rightMargin: 5
                    text: tail
                    color: Theme.text.secondary
                }
            }
        }
    }
}
