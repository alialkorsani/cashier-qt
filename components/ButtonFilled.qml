import QtQuick
import "../theme"

Rectangle {
    property color bgcolor: Theme.primary.main
    property color textColor: Theme.primary.contrastText
    property string text: "button"

    function onClicked() {}

    id: root
    width: textComponent.width + 20
    height: 32
    radius: 5
    color: bgcolor
    Text {
        id: textComponent
        anchors.centerIn: parent
        text: qsTr(root.text)
        color: root.textColor
    }

    MouseArea {
        anchors.fill: parent
        onPressed: root.onClicked(bgcolor)
    }
}
