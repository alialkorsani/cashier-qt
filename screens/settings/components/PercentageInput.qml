import QtQuick 2.15
import QtQuick.Controls
import "../../../theme"

TextField {
    text: "0"
    validator: IntValidator {
        bottom: 0
        top: 99
    }
    color: Theme.text.primary
    verticalAlignment: Qt.AlignCenter
    background: Rectangle {
        color: Theme.divider.light
        radius: 5
    }
    Text {

        anchors {
            top: parent.top
            bottom: parent.bottom
            right: parent.right
            rightMargin: 5
        }
        verticalAlignment: Text.AlignVCenter
        color: parent.color
        text: "%"
    }
}
