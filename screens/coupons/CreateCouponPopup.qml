import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import "../../theme"
import "../../icons"
import "../../components"

Popup {
    id: popup
    property int _id
    property string title
    property string code
    property string off
    property date fromDate
    property date toDate
    property int index

    property bool isUpdate: false
    background: Rectangle {
        anchors.fill: parent
        radius: 10
    }
    clip: true
    width: 400
    height: 360
    parent: Overlay.overlay
    x: Math.round((parent.width - width) / 2)
    y: Math.round((parent.height - height) / 2)
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape
    contentItem: Rectangle {

        color: Theme.bgcolor.paper
        anchors.fill: parent
        radius: 5
        height: childrenRect.height
        Rectangle {
            anchors.fill: parent
            anchors.margins: 10
            id: root
            function onSubmit() {
                var item = {
                    "title": titleInput.text,
                    "code": codeInput.text,
                    "off": offInput.text,
                    "fromDate": activationDate.value,
                    "toDate": expirationDate.value,
                    "isUpdate": isUpdate
                }
                if (isUpdate) {
                    item.id = _id
                    item.index = index
                }
                couponList.appendItem(item)
                popup.close()
            }

            ColumnLayout {
                anchors.left: parent.left
                anchors.right: parent.right
                spacing: 10
                RoundCloseButton {
                    Layout.alignment: Qt.AlignRight
                    function onPressed() {
                        popup.close()
                    }
                }
                RowLayout {
                    id: layout

                    spacing: 10

                    Layout.fillWidth: true
                    Text {
                        text: isUpdate ? "Update Coupon" : 'Add Coupon'
                        font.pixelSize: 20
                    }
                }

                TextInput {
                    Layout.preferredHeight: childrenRect.height
                    Layout.fillWidth: true
                    id: titleInput
                    label: 'Title'
                    text: title
                    placeholder: "Enter coupon title"
                }
                TextInput {
                    enabled: !isUpdate
                    Layout.preferredHeight: childrenRect.height
                    Layout.fillWidth: true
                    id: codeInput
                    label: 'Code'
                    text: code
                    placeholder: "Enter coupon code"
                }
                TextInput {
                    Layout.preferredHeight: childrenRect.height
                    Layout.fillWidth: true
                    id: offInput
                    label: 'Off'
                    text: off
                    placeholder: "Enter discount percentage"
                    validator: IntValidator {
                        bottom: 1
                        top: 99
                    }
                    tail: "%"
                }

                RowLayout {
                    height: childrenRect.height
                    width: parent.width
                    spacing: 10
                    DatePicker {
                        id: activationDate
                        date: popup.fromDate
                        Layout.preferredHeight: childrenRect.height
                        Layout.fillWidth: true
                        label: "Activation date"
                    }
                    DatePicker {
                        id: expirationDate
                        date: popup.toDate
                        Layout.preferredHeight: childrenRect.height
                        Layout.fillWidth: true
                        label: "Expiration date"
                    }
                }

                ButtonFilled {
                    disabled: titleInput.text.length === 0
                              || codeInput.text.length === 0
                              || offInput.text.length === 0
                    Layout.fillWidth: true
                    function onPressed() {
                        root.onSubmit()
                    }

                    text: "Submit"
                }
            }
        }
    }
}
