import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import OrderItemsModel

import "../../theme"
import "../../icons"
import "../../components"
import "../../utils/format.js" as Format

Rectangle {

    id: router
    function goBack() {}
    property var order

    color: Theme.bgcolor.main
    function onBackButtonPressed() {
        router.goBack()
    }

    ColumnLayout {
        anchors {
            fill: parent
            leftMargin: 10
            rightMargin: 10
        }
        AppBar {
            Layout.fillWidth: true
            id: header
            title: "Order " + router.order
            hasSearch: true
            actions: ButtonFilled {
                function onPressed() {
                    var popupComponent = Qt.createComponent(
                                "CreateItemPopup.qml")
                    var popup2 = popupComponent.createObject(router)
                    popup2.open()
                    popup2.closed.connect(function () {
                        popup2.destroy(1)
                    })
                }

                id: addButton
                text: "New Item"
            }
            hasBackButton: true
            function onBackButtonPressed() {
                router.goBack()
            }
        }
        GridView {
            clip: true
            Layout.fillWidth: true
            Layout.fillHeight: true

            id: gridView
            cellWidth: width / 4
            cellHeight: 70
            model: OrderItemsModel {}
            delegate: Rectangle {
                height: gridView.cellHeight - 4
                width: gridView.cellWidth - 4
                color: "red"
            }
        }
    }
}
