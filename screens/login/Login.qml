import QtQuick 2.15
import QtQuick.Layouts

import "../../components"

Rectangle {

    anchors.fill: parent

    ColumnLayout {

        anchors.centerIn: parent
        width: 250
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
        TextInput {
            Layout.preferredHeight: childrenRect.height
            Layout.fillWidth: true
            id: usernameInput
            placeholder: "Username"
        }
        TextInput {
            Layout.preferredHeight: childrenRect.height
            Layout.fillWidth: true
            id: passwordInput
            placeholder: "Password"
        }
        ButtonFilled {
            Layout.fillWidth: true
            text: "login"
            function onPressed() {
                accounts.login(usernameInput.text, passwordInput.text)
            }
        }
    }
}
