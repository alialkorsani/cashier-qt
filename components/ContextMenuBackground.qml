import QtQuick
import QtQuick.Effects
import "../theme"

Rectangle {
    id: contextMenuContainer
    color: Theme.bgcolor.paper
    radius: 5
    implicitWidth: 150
    implicitHeight: 50
    layer.enabled: true
    layer.effect: MultiEffect {
        shadowEnabled: true
        shadowHorizontalOffset: 1
        shadowVerticalOffset: 1
        shadowBlur: 0.2
        shadowColor: "#2E000000"
    }
}
