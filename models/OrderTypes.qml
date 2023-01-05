import QtQuick 2.15

ListModel {

    ListElement {
        _id: "dineIn"
        name: "Dine in"
        taxes: 0
    }
    ListElement {
        _id: "takeAway"
        name: "Take away"
        taxes: 0
    }
    ListElement {
        _id: "delivery"
        name: "Delivery"
        taxes: 20
    }
}
