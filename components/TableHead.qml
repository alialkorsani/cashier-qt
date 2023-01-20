import QtQuick

Rectangle {
    property string text
    property bool hasBorder: true
    width: text.width + 1
    height: 20
    id: root
    color: "transparent"
    Text {
        id: text
        leftPadding: 10
        rightPadding: 10
        text: root.text
    }
    Rectangle {

        visible: hasBorder
        anchors.right: root.right
        width: 1
        color: "#BDBDBD"
        height: 20
    }
}
