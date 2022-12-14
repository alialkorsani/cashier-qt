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
            function goToOrderItemsScreen(order, index) {
                stack.push(orderItemsScreen, {
                               "order": order,
                               "index": index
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
            function goToOrders() {
                const itemToPop = stack.get(0)

                stack.pop(itemToPop)
            }
            function goBack() {
                stack.pop()
            }
        }
    }
}
