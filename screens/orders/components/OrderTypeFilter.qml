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
                text: orderList.filterData.orderTypeLable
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
            function onItemPressed() {
                var filters = orderList.filterData
                filters.orderType = "all"
                filters.orderTypeLable = value
                orderList.filterData = filters
            }
        }

        ContextMenuItem {
            value: "Dine in"
            function onItemPressed() {
                var filters = orderList.filterData
                filters.orderType = "dineIn"
                filters.orderTypeLable = value
                orderList.filterData = filters
            }
        }
        ContextMenuItem {
            value: "Take away"
            function onItemPressed() {
                var filters = orderList.filterData
                filters.orderType = "takeAway"
                filters.orderTypeLable = value
                orderList.filterData = filters
            }
        }
        ContextMenuItem {
            value: "Delivery"
            function onItemPressed() {
                var filters = orderList.filterData
                filters.orderType = "delivery"
                filters.orderTypeLable = value
                orderList.filterData = filters
            }
        }
    }
}
