import QtQuick
import QtQuick.Layouts
import "../theme"

Rectangle {
    property alias body: bodyLoader.sourceComponent
    property alias actions: actionsLoader.sourceComponent
    property string title: ""
    color: Theme.bgcolor.paper
    anchors.fill: parent
    radius: 5
    height: childrenRect.height
    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 10
        ColumnLayout {
            spacing: 10
            anchors {
                left: parent.left
                right: parent.right
            }
            RowLayout {
                id: layout

                spacing: 10
                Layout.preferredHeight: 50
                Layout.fillWidth: true
                Text {

                    text: title
                    font.pixelSize: 20
                }
            }

            Loader {
                Layout.fillWidth: true
                Layout.fillHeight: true
                id: bodyLoader
            }

            Loader {

                id: actionsLoader
                Layout.fillWidth: true
                clip: true
                Layout.preferredHeight: 32
            }
        }
    }
}
