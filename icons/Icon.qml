import QtQuick

Image {
id:image
    property string name: 'home'
    property color color: 'red'
    property int size: 20
    source: name
    fillMode: Image.PreserveAspectFit
    sourceSize.height: size


}
