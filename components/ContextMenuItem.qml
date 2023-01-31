import QtQuick
import QtQuick.Controls
import "../theme"

MenuItem {
    property string value
    function onItemPressed() {}
    contentItem: Text {
        color: parent.enabled ? parent.hovered ? Theme.primary.contrastText : Theme.text.primary : Theme.text.placeHolder
        text: value
    }
    background: Rectangle {
        color: parent.enabled ? parent.hovered ? Theme.primary.main : "transparent" : "transparent"
        radius: 5
    }
    onPressed: {
        onItemPressed()
    }
}
