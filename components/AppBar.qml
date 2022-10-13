import QtQuick
import QtQuick.Controls
import "../theme"
import "../icons"
import "../components"

Rectangle {
    property int innerHeight: 32
    property string title: ""
    property alias actions: actionsLoader.sourceComponent
    property bool hasSearch: false
    property bool hasBackButton: false
    function onBackButtonPressed() {}
    id: root
    color: Theme.bgcolor.main
    height: 80
    width: parent.width

    Rectangle {
        height: root.innerHeight
        width: 300
        color: 'transparent'
        anchors.verticalCenter: root.verticalCenter
        id: titleContainer

        Rectangle {
            clip: true
            color: 'transparent'
            id: backButton
            width: hasBackButton ? 40 : 0
            height: root.innerHeight

            Icon {
                size: root.innerHeight
                anchors.verticalCenter: backButton.verticalCenter
                id: backIcon
                name: IconVault.backOutline
            }

            MouseArea {
                anchors.fill: parent
                onPressed: {
                    root.onBackButtonPressed()
                }
            }
        }
        Text {
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: backButton.right
            font.pixelSize: 22
            text: title
        }
    }

    TextInput {
        visible: root.hasSearch
        id: searchContainer

        height: root.innerHeight
        anchors.verticalCenter: root.verticalCenter
        anchors {

            right: actionsContainer.left
            leftMargin: 20
            rightMargin: 20
        }
        icon: IconVault.searchOutline
        width: 250

        bgcolor: Theme.bgcolor.paper
        placeholder: "Search category.."
    }

    Rectangle {

        height: root.innerHeight
        anchors.verticalCenter: root.verticalCenter
        width: actionsLoader.childrenRect.width
        anchors {
            right: root.right
        }
        id: actionsContainer
        color: 'transparent'
        Loader {
            id: actionsLoader
        }
    }
}
