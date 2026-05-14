import QtQuick
import QtQuick.Controls
import QtMultimedia
Image {
    source: "images/oldk.png"
    anchors.fill: parent
    fillMode: Image.PreserveAspectCrop
    Timer {
        interval: 2000
        running: true
        onTriggered: {
            mainStack.push("EndCredits.qml")
        }
    }
}