import QtQuick
import QtQuick.Controls
import "../icons"
import "../theme"

Rectangle {
    property color bgcolor: Theme.bgcolor.main
    property string placeholder: ''
    property string icon: ''
    property string label: ''
    property string text: textField.text

    width: parent.width
    height: 50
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
            id: root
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

                anchors {
                    left: iconLeft.right
                    right: root.right
                }
                selectByMouse: true
                id: textField
                color: Theme.text.primary
                placeholderTextColor: Theme.text.placeHolder
                placeholderText: qsTr(placeholder)
                background: Rectangle {
                    implicitWidth: parent.width
                    color: 'transparent'
                }
            }
        }
    }
}
