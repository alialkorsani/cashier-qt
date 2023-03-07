import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Qt5Compat.GraphicalEffects
import "../theme"
import "../utils/couponutil.js" as Couponutil

Rectangle {
    id: item
    property color bgcolor
    function onClicked() {}
    function onRightClicked() {}
    function onEntered() {}
    function onExited() {}
    property var status: Couponutil.status(model)

    height: gridView.cellHeight - 4
    width: gridView.cellWidth - 4
    color: bgcolor
    radius: 5
    clip: true
    RowLayout {
        width: parent.width
        height: parent.height
        spacing: 10
        Rectangle {
            color: Theme.bgcolor.main
            width: 50
            height: 50
            radius: 5
            Layout.leftMargin: 5

            Text {
                anchors.centerIn: parent
                text: model.off + "%"
                font.pixelSize: 22
                color: Theme.primary.main
            }
        }
        Rectangle {
            Layout.fillWidth: true

            Column {
                anchors.verticalCenter: parent.verticalCenter
                spacing: 5
                Text {
                    text: model.title
                    font.pixelSize: 14
                    font.bold: true
                }

                Row {
                    spacing: 10
                    Text {
                        text: model.code
                        font.pixelSize: 12
                        color: Theme.text.secondary
                    }
                    Text {
                        text: item.status
                        font.pixelSize: 12
                        color: item.status === "active" ? "green" : item.status
                                                          === "pending" ? "#ec7906" : "red"
                    }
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
