import QtQuick 2.15
import QtQuick.Layouts

import "../../components"
import "../../theme"

Rectangle {

    anchors.fill: parent
    color: Theme.bgcolor.main
    ColumnLayout {

        anchors.centerIn: parent
        width: 250
        spacing: 5
        Rectangle {

            id: logoContainer
            Layout.preferredHeight: 100
            Layout.fillWidth: true
            Image {
                id: logo
                source: "qrc:/cashier/images/logo.png"
                fillMode: Image.PreserveAspectFit
                sourceSize.height: parent.height - 10
                anchors.centerIn: parent
            }
        }
        Text {
            Layout.fillWidth: true
            font.pixelSize: 30
            text: accounts.currentUser?.name
            horizontalAlignment: Text.AlignHCenter
        }
        ButtonFilled {
            Layout.fillWidth: true
            text: "Logout"
            function onPressed() {
                accounts.currentUser = {}
            }
        }
    }
}
