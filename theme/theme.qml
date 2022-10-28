pragma Singleton

import QtQuick
import QtQuick.Controls

QtObject {
    property var primary: QtObject {
        property color dark: '#f77600'
        property color main: '#ff8b36'
        property color light: '#fceee3'
        property color contrastText: "#fff"
    }
    property var secondary: QtObject {
        property color main: '#ebebeb'
        property color contrastText: "#848484"
    }
    property var bgcolor: QtObject {
        property color main: '#f8f8f8'
        property color paper: '#ffffff'
    }
    property var text: QtObject {
        property color primary: '#1a1a1a'
        property color secondary: '#858585'
        property color placeHolder: "#a1a1a3"
    }
    property var divider: QtObject {
        property color dark: '#4d4d4d'
        property color light: '#f6f6f6'
    }
    property var action: QtObject {

        property color active: '#6Bdfdfdf'
        property color hover: '#73ffffff'
    }
    property var breakpoints: QtObject {
        property int xs: 600
        property int sm: 800
        property int md: 1000
    }
}
