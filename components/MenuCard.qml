import QtQuick
import QtQuick.Controls
import "../theme"

Rectangle {
    id: root
    property string name: ''
    height: 190
    width: 180
    color: Theme.bgcolor.paper
    Rectangle {
        id: innerContainer
        anchors.fill: root
        anchors.margins: 10

        Image {

            id: logo
            source: "qrc:/cashier/images/logo.png"
            fillMode: Image.PreserveAspectFit
            sourceSize.height: innerContainer.height - 90
            anchors.horizontalCenter: parent.horizontalCenter
        }
        Text {
            anchors.bottom: innerContainer.bottom
            anchors.left: innerContainer.left
            height: 30
            width: innerContainer.width
            wrapMode: Text.WordWrap
            text: root.name
        }
    }
}
