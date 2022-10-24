import QtQuick 2.15
import QtQuick.Controls 2.5
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../components"
import CategoryModel

Rectangle {
    id: router

    color: Theme.bgcolor.main
    function goToItemsScreen() {}

    //    Connections {
    //        target: categories
    //        function onListChanged() {}
    //        function onAddCategorySuccess(category) {
    //            popup.close()
    //            gridView.model.append(category)
    //        }
    //    }
    //    Connections {
    //        target: items
    //    }
    ColumnLayout {
        anchors {
            fill: parent
            leftMargin: 10
            rightMargin: 10
        }
        AppBar {

            Layout.fillWidth: true
            id: header
            title: "Categories"
            hasSearch: true
            actions: ButtonFilled {
                function onClicked() {
                    popup.open()
                }

                id: addButton

                text: "Add Category"
            }
        }
        GridView {
            clip: true
            Layout.fillWidth: true
            Layout.fillHeight: true

            id: gridView
            cellWidth: width / 3
            cellHeight: 80
            model: CategoryModel {
                list: categoryList
            }
            delegate: Rectangle {
                id: box
                height: gridView.cellHeight - 5
                width: gridView.cellWidth - 5
                property string description
                Text {
                    color: 'red'
                    text: model.description
                }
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
        height: 320

        parent: Overlay.overlay
        x: Math.round((parent.width - width) / 2)
        y: Math.round((parent.height - height) / 2)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        contentItem: CreateCategoryPopup {
            id: popupChild
        }
    }
}
