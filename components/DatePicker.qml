import QtQuick
import QtQuick.Controls
import "../icons"
import "../theme"

Rectangle {
    id: root

    property date date: new Date()
    property color bgcolor: Theme.bgcolor.main
    property string label: ''
    property alias day: dayInput.text
    property alias month: monthInput.text
    property alias year: yearInput.text

    width: parent.width
    height: 32
    day: date.toLocaleString(Qt.locale(), "dd")
    month: date.toLocaleString(Qt.locale(), "MM")
    year: date.toLocaleString(Qt.locale(), "yyyy")
    property string value: year + "-" + (month.length === 1 ? "0" + month : month)
                           + "-" + (day.length === 1 ? "0" + day : day)
    Text {
        opacity: 0.8
        visible: label !== ''
        id: labelComponent
        text: qsTr(label)
        font.pixelSize: 12
        height: label === '' ? 0 : 20
    }

    Rectangle {

        width: parent.width
        height: 32
        color: bgcolor
        radius: 5
        anchors {
            top: labelComponent.bottom
            left: parent.left
            right: parent.right
        }
        Rectangle {
            id: container
            color: 'transparent'

            anchors {
                margins: 5
                fill: parent
            }
            Row {

                TextField {
                    id: dayInput
                    selectByMouse: true
                    color: Theme.text.primary
                    placeholderTextColor: Theme.text.placeHolder
                    placeholderText: "DD"
                    onTextChanged: {
                        console.log("change day")
                        if (text.length === 2) {
                            monthInput.forceActiveFocus()
                        }
                        //                        root.value = new Date(root.year,
                        //                                              parseInt(root.month) - 1, text)
                        root.day = text
                    }
                    validator: RegularExpressionValidator {
                        regularExpression: /^(0?[1-9]|[12][0-9]|3[01])$/
                    }
                    background: Rectangle {
                        // implicitWidth: parent.width
                        color: 'transparent'
                    }
                }
                Text {
                    color: Theme.text.secondary
                    padding: 2
                    text: "/"
                }
                TextField {
                    id: monthInput

                    selectByMouse: true
                    color: Theme.text.primary
                    placeholderTextColor: Theme.text.placeHolder
                    placeholderText: "MM"
                    validator: RegularExpressionValidator {
                        regularExpression: /^(0?[0-9]|1[0-2])$/
                    }
                    onTextChanged: {
                        console.log("change month")
                        if (text.length === 2) {
                            yearInput.forceActiveFocus()
                        } else if (text.length === 0) {
                            dayInput.forceActiveFocus()
                        }
                        //                        root.value = new Date(root.year,
                        //                                              parseInt(text) - 1, root.day)
                        root.month = text
                    }
                    background: Rectangle {
                        // implicitWidth: parent.width
                        color: 'transparent'
                    }
                }
                Text {
                    padding: 2
                    text: "/"
                    color: Theme.text.secondary
                }
                TextField {
                    id: yearInput

                    selectByMouse: true
                    color: Theme.text.primary
                    placeholderTextColor: Theme.text.placeHolder
                    placeholderText: "YYYY"
                    onTextChanged: {
                        console.log("change year")
                        if (text.length === 0) {
                            monthInput.forceActiveFocus()
                        }
                        //                        root.value = new Date(text,
                        //                                              parseInt(root.month) - 1, text)
                        root.year = text
                    }
                    validator: RegularExpressionValidator {
                        regularExpression: /(19|20)[0-9]{2}/
                    }
                    background: Rectangle {
                        // implicitWidth: parent.width
                        color: 'transparent'
                    }
                }
            }
        }
    }
}
