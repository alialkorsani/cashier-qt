import QtQuick
import QtQuick.Layouts

import "../theme"

Rectangle {

    property alias appBar: appBarLoader.sourceComponent
    property alias body: bodyLoader.sourceComponent
    color: Theme.bgcolor.main
    ColumnLayout {
        anchors.fill: parent
        anchors {
            leftMargin: 10
            rightMargin: 10
        }
        Loader {
            Layout.fillWidth: true
            id: appBarLoader
        }
        Loader {
            Layout.fillWidth: true
            clip: true
            Layout.fillHeight: true
            id: bodyLoader
        }
    }
}
