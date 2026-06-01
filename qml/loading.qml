import QtQuick

Rectangle {
    id:loadingPage
    anchors.fill: parent
    Image {
        anchors.fill: parent

        source: "qrc:/images/loading.png"
    }
    Image {
        id: circle
        source: "qrc:/images/loadingcircle.png"
        anchors.horizontalCenter: parent.horizontalCenter
        y:500
        z:3
    }
    RotationAnimation {
            id: rotationAnimator
            target: circle
            property: "rotation"
            from: 0
            to: 360
            duration: 1000
            loops: Animation.Infinite    // 无限循环
        }
    Timer {
        id: runTimer
        interval: { 300 + Math.random()*700 }
        repeat: false
        onTriggered: {
            rotationAnimator.running = false
            console.log("动画停止")
            mainStack.replace("qrc:/qml/ChooseLevel.qml")
        }
    }
    Component.onCompleted: {
        rotationAnimator.running = true
        runTimer.start()
    }
}
