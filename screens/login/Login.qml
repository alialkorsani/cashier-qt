import QtQuick 2.15
import QtQuick.Layouts

import "../../components"
import "../../theme"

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
        Text {
            visible: accounts.needsSetup
            Layout.fillWidth: true
            text: "Create the admin account"
            color: Theme.text.secondary
            horizontalAlignment: Text.AlignHCenter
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
            isPassword: true
        }
        Text {
            id: errorMessage
            visible: text !== ""
            Layout.fillWidth: true
            color: "#c62828"
            wrapMode: Text.WordWrap
        }
        ButtonFilled {
            Layout.fillWidth: true
            text: accounts.needsSetup ? "Create account" : "Login"
            function onPressed() {
                if (accounts.needsSetup) {
                    const created = accounts.createAdmin(usernameInput.text,
                                                         passwordInput.text)
                    errorMessage.text = created ? "" : "Enter a username and a password of at least 8 characters"
                    return
                }
                const loggedIn = accounts.login(usernameInput.text,
                                                passwordInput.text)
                errorMessage.text = loggedIn ? "" : "Wrong username or password"
            }
        }
    }
}
