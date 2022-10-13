import QtQuick 2.15
import "../../components"
import "../../theme"

Rectangle {
    id: route
    function goBack() {}
    required property var category

    //    Connections {
    //        target: categories
    //        function onListChanged() {
    //            console.log(categories.list[0].name)
    //        }
    //        function onAddCategorySuccess(category) {
    //            popup.close()
    //            gridView.model.append(category)
    //        }
    //    }
    anchors.fill: parent
    color: Theme.bgcolor.main

    Rectangle {
        id: root
        anchors {
            fill: parent
            leftMargin: 10
            rightMargin: 10
        }

        AppBar {
            id: header
            title: route.category.name
            hasSearch: true
            hasBackButton: true
            actions: ButtonFilled {
                function onClicked() {
                    popup.open()
                }

                id: addButton

                text: "Add Item"
            }
            function onBackButtonPressed() {
                route.goBack()
            }
        }

        Rectangle {
            color: Theme.bgcolor.main
            width: root.width
            clip: true
            anchors {
                top: header.bottom
                bottom: root.bottom
            }
        }
    }
}
