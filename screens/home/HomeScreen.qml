import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Layouts
import ItemModel
import CategoryModel
import App.settings
import "../../theme"
import "../../icons"
import "../../components"
import "../../utils/format.js" as Format
import "../../utils/model.js" as Model
import "../../models"

Rectangle {
    id: router
    property int category: itemList?.categoryId
    property var order
    property int index
    anchors.fill: parent
    OrderTypes {
        id: orderTypes
    }
    Component.onCompleted: {

        if (order) {
            console.log("coupon", order.coupon)
            currentOrderList.orderType = order.orderType
            currentOrderList.orderNumber = order.orderNumber
            currentOrderList.coupon = order.coupon
            currentOrderList.taxes = Model.find(orderTypes, function (item) {
                return item._id === order.orderType
            }).taxes
            currentOrderList.loadOrder(order.id)
        }
    }
    Component.onDestruction: {
        if (order) {
            currentOrderList.cancelCurrentOrder()
            currentOrderList.applyActiveCoupon()
        }
    }
    function goBack() {}

    function appendItem(model) {

        var order = {
            "id": model.id,
            "name": model.name,
            "itemId": model.id,
            "categoryId": model.categoryId,
            "count": model.count || 1,
            "notes": model.notes || '',
            "price": model.price
        }
        currentOrderList.appendItem(order)
    }

    color: Theme.bgcolor.main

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
                    hasBackButton: order ? true : false
                    function onBackButtonPressed() {
                        router.goBack()
                    }
                    hasSearch: true
                }

                ListView {
                    Layout.preferredHeight: 40
                    Layout.fillWidth: true
                    anchors.margins: 20
                    spacing: 4
                    clip: true
                    model: CategoryModel {
                        list: categoryList
                    }
                    orientation: ListView.Horizontal
                    delegate: Rectangle {

                        width: rowChild.width + 10
                        height: 30
                        color: category
                               === model.id ? Theme.primary.extraLight : Theme.secondary.main
                        radius: 20
                        clip: true

                        RowLayout {
                            id: rowChild
                            Image {
                                anchors.leftMargin: 5
                                Layout.alignment: Qt.AlignVCenter
                                source: "/resources/images/placeholderImage.png"

                                sourceSize.width: 30
                                sourceSize.height: 30
                                fillMode: Image.PreserveAspectCrop
                            }
                            Text {
                                Layout.alignment: Qt.AlignVCenter
                                text: model.name
                                anchors.rightMargin: 5
                                color: category === model.id ? Theme.primary.dark : Theme.secondary.contrastText
                            }
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                itemList.categoryId = model.id
                            }
                        }
                    }
                }
                EmptyState {
                    visible: gridView.count === 0
                    title: "No items found"
                    subtitle: "current category has no items"
                }
                GridView {
                    clip: true
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    id: gridView
                    cellWidth: width / 3
                    cellHeight: 70
                    model: ItemModel {
                        list: itemList
                    }
                    delegate: ItemCard {
                        _id: model.id
                        name: model.name
                        price: Format.toCurrency(model.price)
                        bgcolor: Theme.bgcolor.paper
                        image: model.image
                        function onClicked() {

                            model.categoryId = itemList.categoryId
                            appendItem(model)
                        }
                    }
                }
            }
        }
        Rectangle {
            color: Theme.bgcolor.paper
            Layout.preferredWidth: 250
            Layout.fillHeight: true

            CurrentOrder {
                isUpdate: order ? true : false
                index: router.index
            }
        }
    }
} //    property var menu: {//        "0": [{//                  "name": "Chicken Wings"//              }, {//                  "name": "Chicken Livers and Portuguese Roll"//              }, {//                  "name": "picy Mixed Olives"//              }, {//                  "name": "Hummus with PERI-PERI Drizzle"//              }],//        "1": [{//                  "name": "PERi-PERi Wedges"//              }, {//                  "name": "Corn-On-The-Cob"//              }]//    }//    function navigateToPayment() {}//    id: root//    anchors.fill: parent//    color: Theme.bgcolor.main//    Component.onCompleted: {//    }//    Rectangle {//        id: header//        color: Theme.bgcolor.main//        height: 100//        anchors {//            left: root.left//            top: root.top//            right: cart.left//            leftMargin: 10//            rightMargin: 10//        }//        Text {//            text: qsTr("Wellcome fucking awsome !!")//        }//    }//    Rectangle {//        clip: true//        id: mainView//        color: 'transparent'//        anchors {//            top: header.bottom//            bottom: root.bottom//            left: root.left//            right: cart.left//            margins: 10//        }//        ListView {//            anchors.fill: parent//            model: ListModel {//                ListElement {//                    _id: "0"//                    name: "Appeteasers"//                }//                ListElement {//                    _id: "1"//                    name: "Fino sides"//                }//            }//            delegate: Rectangle {//                id: col//                color: "transparent"//                required property string _id//                required property string name//                width: parent.width//                height: menuItemsContainer.height + (section.height)//                Rectangle {//                    id: section//                    Component.onCompleted: {//                        var menuItems = root.menu[col._id]//                    color: "transparent"//                    height: 50//                    width: parent.width//                    Text {//                        anchors.verticalCenter: parent.verticalCenter//                        font.pixelSize: 20//                        text: qsTr(col.name)//                        color: Theme.primary.main//                    }//                }//                Flow {//                    id: menuItemsContainer//                    anchors {//                        top: section.bottom//                    }//                    width: parent.width//                    anchors.margins: 4//                    spacing: 3//                }//            }//        }//    }//    Rectangle {//        id: cart//        color: Theme.bgcolor.paper//        width: 250//        anchors {//            top: root.top//            bottom: root.bottom//            right: root.right//        }//    }
