import QtQuick
import QtQuick.Layouts

Flickable {
    id: root
    property int columns: 1
    property ListModel model: ListModel {}
    property Component itemDelegate: Item {}
    property Component sectionDelegate: Item {}

    contentHeight: layout.height
    contentWidth: layout.width
    GridLayout {
        id: layout
        columns: 3
        columnSpacing: 0
        rowSpacing: 0
        Component.onCompleted: {
            var lastSection = ""
            for (var i = 0; i < root.model.count; i++) {
                var element = root.model.get(i)
                if (element.section !== lastSection)
                    root.sectionDelegate.createObject(layout, {
                                                          "name": element.section,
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
