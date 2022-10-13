pragma Singleton

import QtQuick
import QtQuick.Controls

QtObject {
    property string path: 'qrc:/cashier/icons/svg/'

    property string home: path + "home.svg"
    property string homeOutline: path + "home-outline.svg"
    property string category: path + "category.svg"
    property string categoryOutline: path + "category-outline.svg"
    property string searchOutline: path + "search-outline.svg"
    property string addImageOutline: path + "add-image-outline.svg"
    property string backOutline: path + "back-outline.svg"
}
