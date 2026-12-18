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
                text: orderList.filterData.dateLable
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
            function onItemPressed() {
                var date = new Date()
                var filters = orderList.filterData
                filters.fromDate = Qt.formatDateTime(date, "yyyy-MM-dd")
                filters.toDate = Qt.formatDateTime(date, "yyyy-MM-dd")
                filters.dateLable = value

                orderList.filterData = filters
            }
        }
        ContextMenuItem {
            value: "Yesterday"
            function onItemPressed() {
                var date = new Date()
                var filters = orderList.filterData
                date.setDate(date.getDate() - 1)
                filters.fromDate = Qt.formatDateTime(date, "yyyy-MM-dd")
                filters.toDate = Qt.formatDateTime(date, "yyyy-MM-dd")
                filters.dateLable = value
                orderList.filterData = filters
            }
        }
        ContextMenuItem {
            value: "This week"
            function onItemPressed() {
                var days = {
                    "Sunday": 0,
                    "Monday": 1,
                    "Tuesday": 2,
                    "Wednesday": 3,
                    "Thursday": 4,
                    "Friday": 5,
                    "Saturday": 6
                }
                var longName = Qt.formatDate(new Date(), "dddd")
                console.log("longName", longName)
                var today = new Date()
                var filters = orderList.filterData
                var firstWeekDay = new Date()
                firstWeekDay.setDate(firstWeekDay.getDate() - days[longName])
                filters.fromDate = Qt.formatDateTime(firstWeekDay, "yyyy-MM-dd")
                filters.toDate = Qt.formatDateTime(today, "yyyy-MM-dd")
                filters.dateLable = value
                orderList.filterData = filters
            }
        }
        ContextMenuItem {
            value: "Last week"
            function onItemPressed() {
                var days = {
                    "Sunday": 0,
                    "Monday": 1,
                    "Tuesday": 2,
                    "Wednesday": 3,
                    "Thursday": 4,
                    "Friday": 5,
                    "Saturday": 6
                }
                var longName = Qt.formatDate(new Date(), "dddd")
                var today = new Date()
                var filters = orderList.filterData
                var firstWeekDay = new Date()
                firstWeekDay.setDate(firstWeekDay.getDate(
                                         ) - (days[longName] + 7))

                filters.fromDate = Qt.formatDateTime(firstWeekDay, "yyyy-MM-dd")
                today.setDate(today.getDate() - days[longName] - 1)
                filters.toDate = Qt.formatDateTime(today, "yyyy-MM-dd")
                filters.dateLable = value
                orderList.filterData = filters
            }
        }
        ContextMenuItem {
            value: "This month"
            function onItemPressed() {

                var date = new Date()
                var filters = orderList.filterData
                filters.fromDate = Qt.formatDateTime(
                            new Date(date.getFullYear(), date.getMonth(), 1),
                            "yyyy-MM-dd")
                filters.toDate = Qt.formatDateTime(date, "yyyy-MM-dd")
                filters.dateLable = value

                orderList.filterData = filters
            }
        }
        ContextMenuItem {
            value: "Last month"
            function onItemPressed() {

                var date = new Date()
                var filters = orderList.filterData
                filters.fromDate = Qt.formatDateTime(
                            new Date(date.getFullYear(), date.getMonth() - 1,
                                     1), "yyyy-MM-dd")
                filters.toDate = Qt.formatDateTime(new Date(date.getFullYear(),
                                                            date.getMonth(),
                                                            0), "yyyy-MM-dd")
                filters.dateLable = value

                orderList.filterData = filters
            }
        }
        ContextMenuItem {
            value: "Custom.."
            function onItemPressed() {}
        }
    }
}
