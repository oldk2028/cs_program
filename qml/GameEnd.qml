import QtQuick
import QtQuick.Controls
import QtMultimedia
Image {
    source: "qrc:/images/oldk.png"
    anchors.fill: parent
    fillMode: Image.PreserveAspectCrop
    Timer {
        interval: 2000
        running: true
        onTriggered: {
            mainStack.push("qrc:/qml/EndCredits.qml")
        }
    }
}