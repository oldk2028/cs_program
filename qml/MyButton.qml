import QtQuick
import QtQuick.Controls

Rectangle {
    id: myButton
    height: 60
    width: 250
    property alias text: buttonText.text
    signal clicked
    color: "transparent"
    Image {
        id: box
        anchors.fill: parent
        source: "qrc:/images/box.png"
    }
    Text {
        id: buttonText
        font.pixelSize: 30
        anchors.centerIn: parent
        color:clickArea.containsMouse ? "black" : "white"
    }
    MouseArea {
        id: clickArea
        anchors.fill: parent
        hoverEnabled: true
        onClicked: {
            myButton.clicked()
        }
        onEntered: console.log("enter")
        onExited: console.log("exit")
    }
    z:10
}