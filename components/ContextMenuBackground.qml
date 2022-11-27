import QtQuick
import Qt5Compat.GraphicalEffects
import "../theme"

Rectangle {
    id: contextMenuContainer
    color: Theme.bgcolor.paper
    radius: 5
    implicitWidth: 150
    implicitHeight: 50
    layer.enabled: true
    layer.effect: DropShadow {
        anchors.fill: contextMenuContainer
        horizontalOffset: 1
        verticalOffset: 1
        radius: 4
        color: "#2E000000"
        samples: 9
        source: contextMenuContainer
    }
}
