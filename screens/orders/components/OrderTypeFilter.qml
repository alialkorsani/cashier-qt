import QtQuick 2.15
import QtQuick.Controls
import "../../../theme"
import "../../../components"
import "../../../models"

Column {
    OrderTypes {
        id: orderTypes
    }
    spacing: 2
    Text {
        font.pixelSize: 11
        text: "Order Type"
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
                text: "All"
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
            value: "All"
            function onItemPressed() {}
        }

        ContextMenuItem {
            value: "Dine in"
            function onItemPressed() {}
        }
        ContextMenuItem {
            value: "Take away"
            function onItemPressed() {}
        }
        ContextMenuItem {
            value: "Delivery"
            function onItemPressed() {}
        }
    }
}
