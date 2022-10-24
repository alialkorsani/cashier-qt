import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../components"

Rectangle {
    property var menuModel: ListModel {}
    property var categoriesModel: ListModel {}

    anchors.fill: parent
    id: router
    color: Theme.bgcolor.main

    function goToItemsScreen() {}

    RowLayout {
        height: parent.height
        width: parent.width
        spacing: 0
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: Theme.bgcolor.main
            ColumnLayout {
                anchors {
                    fill: parent
                    leftMargin: 10
                    rightMargin: 10
                }
                AppBar {

                    Layout.fillWidth: true
                    id: header
                    title: "Menu"
                    hasSearch: true
                    actions: ButtonFilled {
                        function onClicked() {
                            popup.open()
                        }

                        id: addButton

                        text: "Add Category"
                    }
                }
                Rectangle {
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                }


                /*ListView{

                    id: view
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    model: ListModel {}
                    delegate: Rectangle {
                        required property string id
                        height: childrenRect.height
                        width: view.width

                        Text {
                            id: name
                            text: qsTr("text")
                        }
                        GridLayout {
                            id: gridLayout
                            anchors.top: name.bottom
                            columns: 3
                            columnSpacing: 5
                            rowSpacing: 5
                            Repeater {
                                id: id
                                model: ListModel {}
                                ItemCard {
                                    height: 180
                                    width: 150
                                }
                            }
                        }
                    }
                }*/
            }
        }
        Rectangle {
            color: Theme.bgcolor.paper
            Layout.preferredWidth: 250
            Layout.fillHeight: true
            ColumnLayout {}
        }
    }
} //    property var menu: {//        "0": [{//                  "name": "Chicken Wings"//              }, {//                  "name": "Chicken Livers and Portuguese Roll"//              }, {//                  "name": "picy Mixed Olives"//              }, {//                  "name": "Hummus with PERI-PERI Drizzle"//              }],//        "1": [{//                  "name": "PERi-PERi Wedges"//              }, {//                  "name": "Corn-On-The-Cob"//              }]//    }//    function navigateToPayment() {}//    id: root//    anchors.fill: parent//    color: Theme.bgcolor.main//    Component.onCompleted: {//    }//    Rectangle {//        id: header//        color: Theme.bgcolor.main//        height: 100//        anchors {//            left: root.left//            top: root.top//            right: cart.left//            leftMargin: 10//            rightMargin: 10//        }//        Text {//            text: qsTr("Wellcome fucking awsome !!")//        }//    }//    Rectangle {//        clip: true//        id: mainView//        color: 'transparent'//        anchors {//            top: header.bottom//            bottom: root.bottom//            left: root.left//            right: cart.left//            margins: 10//        }//        ListView {//            anchors.fill: parent//            model: ListModel {//                ListElement {//                    _id: "0"//                    name: "Appeteasers"//                }//                ListElement {//                    _id: "1"//                    name: "Fino sides"//                }//            }//            delegate: Rectangle {//                id: col//                color: "transparent"//                required property string _id//                required property string name//                width: parent.width//                height: menuItemsContainer.height + (section.height)//                Rectangle {//                    id: section//                    Component.onCompleted: {//                        var menuItems = root.menu[col._id]//                    color: "transparent"//                    height: 50//                    width: parent.width//                    Text {//                        anchors.verticalCenter: parent.verticalCenter//                        font.pixelSize: 20//                        text: qsTr(col.name)//                        color: Theme.primary.main//                    }//                }//                Flow {//                    id: menuItemsContainer//                    anchors {//                        top: section.bottom//                    }//                    width: parent.width//                    anchors.margins: 4//                    spacing: 3//                }//            }//        }//    }//    Rectangle {//        id: cart//        color: Theme.bgcolor.paper//        width: 250//        anchors {//            top: root.top//            bottom: root.bottom//            right: root.right//        }//    }
