import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Qt5Compat.GraphicalEffects
import "../theme"

Rectangle {
    id: item
    property string _id
    property string name
    property string image
    property color bgcolor
    function onClicked() {}
    function onRightClicked() {}
    function onEntered() {}
    function onExited() {}
    height: gridView.cellHeight - 4
    width: gridView.cellWidth - 4
    color: bgcolor
    radius: 5
    clip: true
    Rectangle {
        anchors.fill: parent
        anchors.margins: 5
        color: 'transparent'
        Rectangle {
            id: imageComponent
            anchors.verticalCenter: parent.verticalCenter
            height: parent.height
            width: parent.height
            color: Theme.bgcolor.main
            clip: true
            Image {

                // anchors.fill: parent
                source: item.image === "data:image/jpg;base64," ? "qrc:/cashier/images/placeholderImage.png" : item.image
                sourceSize.height: parent.height
                sourceSize.width: parent.height
                smooth: true
                fillMode: Image.PreserveAspectCrop
            }
        }
        Text {
            anchors.left: imageComponent.right
            anchors.leftMargin: 10
            anchors.verticalCenter: parent.verticalCenter
            text: name
            font.pixelSize: 12
        }

        MouseArea {
            anchors.fill: parent
            acceptedButtons: Qt.LeftButton | Qt.RightButton
            onClicked: function (mouse) {
                if (mouse.button === Qt.RightButton)
                    onRightClicked()

                if (mouse.button === Qt.LeftButton) {
                    item.onClicked()
                }
            }
            hoverEnabled: true
            onEntered: onEntered
            onExited: onExited
        }
    }
}
