import QtQuick
import "../theme"
import "../icons"

Rectangle {
    function onPressed() {}

    height: 15
    width: 15
    radius: 15
    color: Theme.error.main
    Icon {
        id: closeIcon
        opacity: 0
        anchors.centerIn: parent
        name: IconVault.close
        width: 10
        height: 10
    }
    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onEntered: {
            closeIcon.opacity = 1
        }
        onExited: {
            closeIcon.opacity = 0
        }

        onPressed: {
            parent.onPressed()
        }
    }
}
