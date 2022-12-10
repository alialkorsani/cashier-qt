import QtQuick 2.15
import QtQuick.Controls
import "../../theme"
import "../../icons"
import "../home"

Item {
    anchors.fill: parent
    StackView {
        anchors.fill: parent
        id: stack
        initialItem: ordersScreen
    }
    Component {
        id: ordersScreen

        OrdersScreen {
            function goToOrderItemsScreen(order) {
                stack.push(orderItemsScreen, {
                               "order": order
                           })
            }
        }
    }
    Component {
        id: orderItemsScreen
        OrderItemsScreen {
            function goBack() {
                stack.pop()
            }
            function goToEditOrderScreen(order, index) {
                console.log("index", index)
                stack.push(editOrderScreen, {
                               "order": order,
                               "index": index
                           })
            }
        }
    }
    Component {
        id: editOrderScreen
        HomeScreen {
            function goBack() {
                stack.pop()
            }
        }
    }
}
