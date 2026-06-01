import QtQuick
import QtQuick.Controls
Rectangle {
    id: winPage
    anchors.fill: parent
    Image {
        id: win
        anchors.horizontalCenter: parent.horizontalCenter
        y:300
        source: "qrc:/images/win1.png"
    }
    Timer {
        running: true
        interval: 1000
        onTriggered: endWin.enabled = true
    }
    MouseArea {
        id: endWin
        anchors.fill: parent
        enabled: false
        onClicked: {
            console.log("data",gameData.unlocked, "  ", gameData.curLevel)
            if (gameData.curLevel + 1 === gameData.unlocked) {
                gameData.unlocked += 1;
                gameData.curLevel += 1;
            }
            mainStack.pop();
        }
    }
}
