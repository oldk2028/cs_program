import QtQuick
import QtQuick.Controls
import QtMultimedia
Rectangle {
    id: mainWindow
    color: "black"
    StackView {
        id: mainStack
        anchors.fill: parent
        initialItem: Logo { }
        pushEnter: Transition {
            OpacityAnimator {
                from: 0
                to: 1
                duration: 500
                easing.type: Easing.OutCubic
            }
        }
        pushExit: Transition {
            OpacityAnimator {
                from: 1
                to: 0
                duration: 500
                easing.type: Easing.OutCubic
            }
        }

        popEnter: Transition {
            OpacityAnimator {
                from: 0
                to: 1
                duration: 500
                easing.type: Easing.OutCubic
            }
        }
        popExit: Transition {
            OpacityAnimator {
                from: 1
                to: 0
                duration: 500
                easing.type: Easing.OutCubic
            }
        }
        replaceEnter: Transition {
            OpacityAnimator {
                from: 0
                to: 1
                duration: 500
                easing.type: Easing.OutCubic
            }
        }
        replaceExit: Transition {
            OpacityAnimator {
                from: 1
                to: 0
                duration: 500
                easing.type: Easing.OutCubic
            }
        }
    }
    signal startGame(int levelId)
    function showWinScreen() {
        mainStack.push("qrc:/qml/Win.qml")
    }
    function showLoseScreen() {
        mainStack.push("qrc:/qml/Lose.qml")
    }
}
