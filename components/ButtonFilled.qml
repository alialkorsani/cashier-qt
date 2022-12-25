import QtQuick
import "../theme"

Rectangle {
    property bool disabled: false
    property color bgcolor: disabled ? Theme.primary.disabled : Theme.primary.main
    property color textColor: Theme.primary.contrastText
    property string text: "button"
    function onPressed() {}

    id: root
    width: textComponent.width + 20
    height: 32
    radius: 5
    color: disabled ? Theme.primary.disabled : bgcolor

    Text {
        id: textComponent
        anchors.centerIn: parent
        text: root.text
        color: root.textColor
    }

    MouseArea {
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        enabled: !disabled
        onEntered: {
            bgcolor = Theme.primary.light
        }
        onExited: {
            bgcolor = Theme.primary.main
        }

        onPressed: {
            root.onPressed()
            bgcolor = Theme.primary.dark
        }
        onReleased: {
            bgcolor = Theme.primary.light
        }
        anchors.fill: parent
    }
}
