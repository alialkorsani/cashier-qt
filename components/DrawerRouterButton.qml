import QtQuick
import "../icons"
import "../theme"

Rectangle {
    id: container
    property string icon
    property bool isActive
    width: root.drawerWidth
    height: drawer.cellHeight

    Icon {
        id: routeIcon
        name: icon
        size: drawer.buttonHeight / 2
        anchors.centerIn: parent
    }

    Rectangle {
        id: indicator
        height: drawer.buttonHeight / 2
        width: 2
        color: isActive ? Theme.primary.main : "transparent"
        anchors.right: parent.right
        anchors.baseline: routeIcon.baseline
    }

    MouseArea {
        anchors.fill: parent
        onPressed: {
            root.activeScreen = id
            loader.source = route
        }
    }
}
