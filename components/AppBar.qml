import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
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
    color: 'transparent'
    height: 80
    width: parent.width

    RowLayout {
        id: layout
        anchors.fill: parent
        spacing: 10
        anchors {
            topMargin: 10
            bottomMargin: 10
        }
        Rectangle {
            visible: hasBackButton
            color: 'transparent'
            Layout.preferredWidth: 25
            Layout.fillHeight: true
            Icon {
                size: 25
                anchors.verticalCenter: parent.verticalCenter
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
            font.pixelSize: 22
            text: root.title
            Layout.fillWidth: true
            Layout.preferredWidth: 40
            horizontalAlignment: Text.AlignLeft
        }
        TextInput {
            Layout.preferredWidth: 250
            Layout.preferredHeight: 32
            visible: root.hasSearch
            id: searchContainer
            icon: IconVault.searchOutline
            bgcolor: Theme.bgcolor.paper
            placeholder: "Search category.."
        }

        Loader {
            Layout.preferredHeight: 32
            Layout.preferredWidth: 100
            id: actionsLoader
            //Layout.preferredWidth: actionsLoader.childrenRect
        }
    }
}
