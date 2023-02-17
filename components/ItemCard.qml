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
    property string price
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
    RowLayout {
        height: parent.height - 8
        width: parent.width - 8
        anchors.centerIn: parent

        Rectangle {
            Layout.preferredHeight: parent.height
            Layout.preferredWidth: parent.height
            color: "transparent"
            clip: true

            Image {
                id: img
                source: image !== "" ? "file://"
                                       + image : "qrc:/cashier/images/placeholderImage.png"
                sourceSize.height: parent.height
                sourceSize.width: parent.height
                smooth: true
                fillMode: Image.PreserveAspectCrop
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: 'transparent'
            ColumnLayout {
                anchors.verticalCenter: parent.verticalCenter
                spacing: 10
                Text {
                    text: item.name
                    font.pixelSize: 13
                    font.weight: 500
                }
                Text {
                    text: item.price
                    color: Theme.primary.main
                }
            }
        }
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
