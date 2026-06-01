import QtQuick
import QtQuick.Controls
import QtMultimedia
Image {
    source: "qrc:/images/oldk.png"
    anchors.fill: parent
    fillMode: Image.PreserveAspectCrop
    Timer {
        interval: 200
        running: true
        onTriggered: {
            mainStack.replace("qrc:/qml/MainMenu.qml")
        }
    }
}