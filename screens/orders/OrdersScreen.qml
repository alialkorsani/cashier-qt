import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../components"
import OrderModel

Rectangle {
    id: router
    color: Theme.bgcolor.main
    function goToItemsScreen() {}

    ColumnLayout {
        anchors {
            fill: parent
            leftMargin: 10
            rightMargin: 10
        }
        AppBar {

            Layout.fillWidth: true
            id: header
            title: "Orders"
            hasSearch: true
            //            actions: ButtonFilled {
            //                function onClicked() {
            //                    popup.open()
            //                }

            //                id: addButton

            //                text: "Add Category"
            //            }
        }
        ListView {
            clip: true
            Layout.fillWidth: true
            Layout.fillHeight: true
            id: listView
            spacing: 5
            model: OrderModel {
                list: orderList
            }
            delegate: Rectangle {
                height: 50
                Text {
                    id: name
                    text: qsTr("text")
                }
            }
        }
    }
}
