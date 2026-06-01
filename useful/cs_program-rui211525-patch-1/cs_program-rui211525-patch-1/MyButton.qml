import QtQuick
import QtQuick.Controls

Button {
    id: myButton

    font.family: "Microsoft YaHei"
    font.pixelSize: 30
    background: Rectangle {
        id: bg
        radius: 16
        implicitHeight: 40
        implicitWidth: 300
        color: "green"
    }
    states: State {
        name: "hovered"
        when: myButton.hovered
        PropertyChanges { target: bg; color: "orange" }
    }

    transitions: Transition {
        from: ""; to: "hovered"
        ColorAnimation { target: bg; property: "color"; duration: 200 }
    }
}