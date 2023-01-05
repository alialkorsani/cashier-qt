import QtQuick 2.15
import QtQuick.Layouts
import QtQuick.Controls
import "../../../theme"
import "../../../components"
import "../../../utils/format.js" as Format

Rectangle {
    //    height: 70
    //    anchors.fill: parent
    width: parent.width
    Rectangle {
        anchors.verticalCenter: parent.verticalCenter
        anchors.margins: 10
        anchors.fill: parent
        width: parent.width
        RowLayout {
            width: parent.width
            spacing: 10
            DateFilter {}
            OrderTypeFilter {}

            Rectangle {
                Layout.fillWidth: true
            }

            Column {
                spacing: 2
                Text {
                    font.pixelSize: 11
                    text: "Taxes"
                }
                Rectangle {
                    radius: 10
                    width: childrenRect.width
                    height: 30

                    Text {

                        anchors.verticalCenter: parent.verticalCenter
                        text: Format.toCurrency(orderList.totalTaxes)
                        color: Theme.primary.main
                    }
                }
            }
            Rectangle {
                height: 30
                width: 1.5
                color: Theme.divider.light
            }
            Column {
                spacing: 2
                Text {
                    font.pixelSize: 11
                    text: "Total Income"
                }
                Rectangle {
                    radius: 10
                    width: childrenRect.width
                    height: 30

                    Text {

                        anchors.verticalCenter: parent.verticalCenter
                        text: Format.toCurrency(orderList.totalIncome)
                        color: Theme.primary.main
                    }
                }
            }
        }
    }
}
