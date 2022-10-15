import QtQuick 2.15
import QtQuick.Controls
import "../../theme"
import "../../icons"
import "../items"

Item {
    anchors.fill: parent
    StackView {
        anchors.fill: parent
        id: stack
        initialItem: categoriesScreen
    }
    Component {
        id: categoriesScreen

        CategoriesScreen {
            function goToItemsScreen(category) {
                stack.push(itemsScreen, {
                               "category": category
                           })
            }
        }
    }

    Component {
        id: itemsScreen

        ItemsScreen {
            function goBack() {
                stack.pop()
            }
        }
    }
}
