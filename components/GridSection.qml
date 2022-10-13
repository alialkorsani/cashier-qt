import QtQuick
import QtQuick.Layouts

Flickable {
    id: root
    anchors.fill: parent
    contentHeight: layout.height
    contentWidth: parent.width

    property int columns: 1
    property int columnSpacing: 1
    property int rowSpacing: 1
    property ListModel model: ListModel {}
    property Component itemDelegate: Item {}
    property Component sectionDelegate: Item {}

    GridLayout {
        id: layout
        columns: root.columns
        columnSpacing: root.columnSpacing
        rowSpacing: root.rowSpacing
        Component.onCompleted: {
            var lastSection = ""
            for (var i = 0; i < root.model.count; i++) {
                var element = root.model.get(i)
                if (element.section !== lastSection)
                    root.sectionDelegate.createObject(layout, {
                                                          "name": element.category,
                                                          "Layout.columnSpan": root.columns
                                                      })

                root.itemDelegate.createObject(layout, {
                                                   "name": element.name
                                               })
                lastSection = element.section
            }
        }
    }
}
