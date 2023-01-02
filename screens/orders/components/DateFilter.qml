import QtQuick 2.15
import QtQuick.Controls
import "../../../theme"
import "../../../components"

Column {
    spacing: 2
    Text {
        font.pixelSize: 11
        text: "Date"
    }
    Rectangle {
        radius: 10
        width: 100
        height: 30
        color: Theme.bgcolor.main

        Rectangle {
            anchors.margins: 5
            color: "transparent"
            anchors.fill: parent
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: "Today"
                color: Theme.primary.main
            }
        }

        MouseArea {
            anchors.fill: parent
            onPressed: {
                contextMenu.x = parent.childrenRect.x
                contextMenu.y = parent.y + 35
                contextMenu.open()
            }
        }
    }

    Menu {
        id: contextMenu
        background: ContextMenuBackground {}
        ContextMenuItem {
            value: "Today"
            function onItemPressed() {}
        }
        ContextMenuItem {
            value: "Yesterday"
            function onItemPressed() {}
        }
        ContextMenuItem {
            value: "This week"
            function onItemPressed() {}
        }
        ContextMenuItem {
            value: "This month"
            function onItemPressed() {}
        }
        ContextMenuItem {
            value: "Custom.."
            function onItemPressed() {}
        }
    }
}
