import QtQuick

Rectangle {
    property string selectedColor: '#000'

    function onSelectColor(color) {
        console.log(color)
        selectedColor = color
        for (var i = 0; i < colorsContainer.children.length; i++) {
            var child = colorsContainer.children[i]
            if (child.bgcolor === color) {
                child.selected = true
            } else {
                child.selected = false
            }
        }
    }

    width: parent.width
    height: colorsContainer.childrenRect.height + labelComponent.height + 10
    Text {

        opacity: 0.8
        id: labelComponent
        text: "Choose a color"
        font.pixelSize: 12
        height: 20
    }

    Flow {
        id: colorsContainer
        width: parent.width
        anchors {
            top: labelComponent.bottom
        }
        anchors.margins: 4
        spacing: 10
        Component.onCompleted: {
            var colors = ['#000', '#d22b5f', '#0172ff', '#d2690d', '#b1da60', '#d2690d', '#d22b5f', '#b1da60']
            for (var i = 0; i < colors.length; i++) {
                var component = Qt.createComponent('./ColorButton.qml')
                var object = component.createObject(colorsContainer)
                object.bgcolor = colors[i]
                object.selected = colors[i] === selectedColor
                object.clicked.connect(onSelectColor)
            }
        }
    }
}
