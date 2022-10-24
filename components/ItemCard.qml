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
    required property string price
    function onClicked() {}

    height: gridView.cellHeight - 4
    width: gridView.cellWidth - 4
    color: Theme.bgcolor.paper
    radius: 5
    clip: true
    RowLayout {
        height: parent.height - 8
        width: parent.width - 8
        anchors.centerIn: parent

        Rectangle {
            Layout.preferredHeight: parent.height
            Layout.preferredWidth: parent.height
            color: Theme.bgcolor.main
            clip: true
            Image {
                anchors.centerIn: parent
                // anchors.fill: parent
                source: item.image === "data:image/jpg;base64," ? "qrc:/cashier/images/placeholderImage.png" : item.image
                sourceSize.height: parent.height
                sourceSize.width: parent.height
                smooth: true
                fillMode: Image.PreserveAspectCrop
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: 'transparent'
            ColumnLayout {
                anchors.verticalCenter: parent.verticalCenter
                spacing: 10
                Text {

                    text: item.name
                    color: item.itemColor
                    font.pixelSize: 13
                    font.weight: 500
                }
                Text {
                    text: item.price
                    color: Theme.primary.main
                }
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        //        Layout.alignment: Qt.AlignAbsolute
        //        Layout.preferredHeight: parent.height
        //        Layout.preferredWidth: parent.width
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


    /*RowLayout{
        //        anchors {
        //            left: parent.left
        //            right: parent.right
        //        }
        anchors.fill: parent
        anchors.margins: 5
        color: 'transparent'
        Rectangle {
            id: imageComponent
            anchors.verticalCenter: parent.verticalCenter
            Layout.preferredHeight: parent.height
            Layout.preferredWidth: parent.height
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
    }*/
}
