import QtQuick
import QtQuick.Controls
import QtMultimedia

Window {
    visible: true
    width: Screen.width
    height: Screen.height

    flags: Qt.FramelessWindowHint
    title: qsTr("GameName")
    
    StackView {
        id: mainStack
        anchors.fill: parent
        initialItem: Logo { }
    }
    
}
