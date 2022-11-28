import QtQuick
import QtQuick.Layouts

import "../theme"

Rectangle {
    Layout.alignment: Qt.AlignCenter
    height: 300
    Rectangle {
        anchors.centerIn: parent
        width: 300
        height: 300
        color: 'transparent'
        ColumnLayout {
            anchors.fill: parent
            Image {
                id: image
                source: "qrc:/cashier/images/empty.svg"
                fillMode: Image.PreserveAspectFit
                sourceSize.width: parent.width
                Layout.alignment: Qt.AlignHCenter
            }
            Text {
                Layout.alignment: Qt.AlignHCenter
                text: "No data found"
                color: Theme.text.primary

                font.pixelSize: 18
            }
            Text {
                Layout.alignment: Qt.AlignHCenter
                text: "No data found"
                color: Theme.text.secondary

                font.pixelSize: 16
            }
        }
    }
}
