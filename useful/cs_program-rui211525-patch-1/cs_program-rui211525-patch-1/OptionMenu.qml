import QtQuick
import QtQuick.Controls
import QtMultimedia
Page {
    title : "   选      项   "
    anchors.fill: parent
    Column {
        anchors.centerIn: parent
        spacing: 40
        MyButton {
            text: "   待      定   "
            onClicked: {

            }
        }
        MyButton {
            text: "   返      回   "
            onClicked: {
                mainStack.pop()
            }
        }

    }
}