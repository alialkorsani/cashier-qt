import QtQuick
import QtQuick.Layouts
import "../theme"

Rectangle {
    height: childrenRect.height
    function onIncrease() {}
    function onDescrease() {}
    property int value: 0
    RowLayout {

        Rectangle {
            Layout.preferredHeight: 16
            Layout.preferredWidth: 16
            radius: 8
            color: Theme.secondary.main
            Text {
                color: Theme.text.secondary
                anchors.centerIn: parent
                text: "-"
                font.pixelSize: 11
            }
            MouseArea {
                anchors.fill: parent
                onPressed: onDescrease()
            }
        }
        Text {
            font.pixelSize: 11
            text: value
        }
        Rectangle {
            height: 16
            width: 16
            radius: 8
            color: Theme.secondary.main
            Text {
                font.pixelSize: 11
                color: Theme.text.secondary
                anchors.centerIn: parent
                text: "+"
            }
            MouseArea {
                anchors.fill: parent
                onPressed: onIncrease()
            }
        }
    }
}
