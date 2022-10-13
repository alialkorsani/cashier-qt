import QtQuick
import "../theme"

Rectangle {

    property bool selected: false
    property string bgcolor: "#000"
    signal clicked(string color)
    height: 20
    width: 20
    radius: 10
    color: bgcolor
    border.color: Theme.divider.dark
    border.width: selected ? 2 : 0
    MouseArea {
        anchors.fill: parent
        onPressed: {
            parent.clicked(bgcolor)
        }
    }
}
