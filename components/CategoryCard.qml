import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Qt5Compat.GraphicalEffects
import "../theme"

Rectangle {
    id: item
    required property string id
    required property string name
    required property string itemColor
    required property string image
    function onClicked() {}

    height: gridView.cellHeight - 4
    width: gridView.cellWidth - 4
    color: Theme.bgcolor.paper
    radius: 5
    clip: true
    Rectangle {
        anchors.fill: parent
        anchors.margins: 5
        color: 'transparent'
        Rectangle {
            id: imageComponent
            anchors.verticalCenter: parent.verticalCenter
            height: parent.height
            width: parent.height
            color: Theme.bgcolor.main
            clip: true
            Image {

                // anchors.fill: parent
                source: item.image === "data:image/jpg;base64," ? "qrc:/cashier/images/placeholderImage.png" : item.image
                sourceSize.height: parent.height
                sourceSize.width: parent.height
                smooth: true
                fillMode: Image.PreserveAspectCrop
            }
        }
        Text {
            anchors.left: imageComponent.right
            anchors.leftMargin: 10
            anchors.verticalCenter: parent.verticalCenter
            text: item.name
            color: item.itemColor
            font.pixelSize: 16
            font.weight: 500
        }

        MouseArea {
            anchors.fill: parent
            acceptedButtons: Qt.LeftButton | Qt.RightButton
            onClicked: function (mouse) {
                if (mouse.button === Qt.RightButton)
                    contextMenu.popup()
                if (mouse.button === Qt.LeftButton) {
                    item.onClicked({
                                       "id": item.id,
                                       "name": item.name,
                                       "color": item.color
                                   })
                }
            }
            hoverEnabled: true
            onEntered: {
                if (!contextMenu.visible)
                    item.color = Theme.action.hover
            }
            onExited: {
                if (!contextMenu.visible)
                    item.color = Theme.bgcolor.paper
            }
            Menu {
                id: contextMenu
                onVisibleChanged: function () {
                    if (contextMenu.visible) {
                        item.color = Theme.action.active
                    } else {
                        item.color = Theme.bgcolor.paper
                    }
                }
                background: Rectangle {
                    id: contextMenuContainer

                    color: Theme.bgcolor.paper
                    radius: 5
                    implicitWidth: 150
                    implicitHeight: 50
                    layer.enabled: true
                    layer.effect: DropShadow {
                        anchors.fill: contextMenuContainer
                        horizontalOffset: 1
                        verticalOffset: 1
                        radius: 4
                        color: "#2E000000"
                        samples: 9
                        source: contextMenuContainer
                    }
                }

                MenuItem {
                    contentItem: Text {
                        color: parent.hovered ? Theme.primary.contrastText : Theme.text.primary
                        text: "Edit"
                    }
                    background: Rectangle {
                        color: parent.hovered ? Theme.primary.main : "transparent"
                        radius: 5
                    }
                }
                MenuItem {
                    contentItem: Text {
                        color: parent.hovered ? Theme.primary.contrastText : Theme.text.primary
                        text: "Delete"
                    }
                    background: Rectangle {
                        color: parent.hovered ? Theme.primary.main : "transparent"
                        radius: 5
                    }
                }
            }
        }
    }
}
