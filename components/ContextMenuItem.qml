import QtQuick
import QtQuick.Controls
import "../theme"

MenuItem {
    property string value
    function onItemPressed() {}
    contentItem: Text {
        color: parent.hovered ? Theme.primary.contrastText : Theme.text.primary
        text: value
    }
    background: Rectangle {
        color: parent.hovered ? Theme.primary.main : "transparent"
        radius: 5
    }
    onPressed: {
        onItemPressed()
    }
}
