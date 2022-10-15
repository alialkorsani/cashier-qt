import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../components"

Rectangle {
    id: router
    function goBack() {}
    property var category

    Connections {
        target: items
        function onAddItemSuccess(item) {
            popup.close()
            gridView.model.append(item)
        }
    }
    color: Theme.bgcolor.main
    function goToItemsScreen() {}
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
            title: router.category.name
            hasSearch: true

            actions: ButtonFilled {
                function onClicked() {
                    popup.open()
                }

                id: addButton

                text: "Add Item"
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
            Component.onCompleted: {
                var list = items.list
                for (var i = 0; i < list.length; i++) {
                    gridView.model.append(list[i])
                    console.log('item : ', list[i].name)
                }
            }
            id: gridView
            cellWidth: width / 3
            cellHeight: 80
            model: ListModel {}
            delegate: CategoryCard {
                function onClicked(category) {
                    items.setCategory(category.id)
                    router.goToItemsScreen(category)
                }
            }
        }
    }

    Popup {
        background: Rectangle {
            anchors.fill: parent
            radius: 10
        }
        clip: true
        id: popup
        width: 400
        height: 380

        parent: Overlay.overlay
        x: Math.round((parent.width - width) / 2)
        y: Math.round((parent.height - height) / 2)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        contentItem: CreateItemPopup {}
    }
}
