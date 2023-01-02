import QtQuick 2.15
import QtQuick.Layouts
import QtQuick.Controls
import "../../../theme"
import "../../../components"

Rectangle {
    //    height: 70
    //    anchors.fill: parent
    Rectangle {
        anchors.verticalCenter: parent.verticalCenter
        anchors.margins: 10
        anchors.fill: parent

        RowLayout {
            spacing: 10
            DateFilter {}
            OrderTypeFilter {}
        }
    }
}
