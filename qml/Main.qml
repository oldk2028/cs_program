import QtQuick
import QtQuick.Controls
import QtMultimedia
Rectangle {
    id: mainWindow
    StackView {
        id: mainStack
        anchors.fill: parent
        initialItem: Logo { }
    }
    signal startGame(int levelId)
    function showWinScreen() {
        mainStack.push("qrc:/qml/Win.qml")
    }
    function showLoseScreen() {
        mainStack.push("qrc:/qml/Lose.qml")
    }
}
