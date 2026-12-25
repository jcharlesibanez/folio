import QtQuick

// One line of typing, in a pill at the bottom: searching, passwords
Rectangle {
    id: prompt
    property var done: null
    readonly property bool open: input.activeFocus && opacity > 0
    function ask(label, secret, callback) { name.text = label; input.text = ""; input.echoMode = secret ? TextInput.Password : TextInput.Normal; done = callback; opacity = 1; input.forceActiveFocus(); }
    function close() { opacity = 0; done = null; parent.forceActiveFocus(); }
    width: 460; height: 44; radius: 22
    color: "#e60c0000"; border { width: 1; color: "red" }
    opacity: 0; visible: opacity > 0
    Behavior on opacity { NumberAnimation { duration: 140 } }
    MouseArea { anchors.fill: parent; onPressed: input.forceActiveFocus() }
    Text { id: name; x: 20; anchors.verticalCenter: parent.verticalCenter; color: "#c79a9a"; font { family: "SF Pro Text"; pixelSize: 15 } }
    TextInput {
        id: input
        anchors { left: name.right; leftMargin: 12; right: parent.right; rightMargin: 20; verticalCenter: parent.verticalCenter }
        clip: true
        color: "white"; selectionColor: "red"; font { family: "SF Pro Text"; pixelSize: 15 }
        Keys.onPressed: e => {
            if (e.key === Qt.Key_Escape) { prompt.close(); e.accepted = true; }
            else if (e.key === Qt.Key_Return || e.key === Qt.Key_Enter) { const f = prompt.done, t = text; prompt.close(); if (f) f(t); e.accepted = true; }
            else if (e.key === Qt.Key_Tab) e.accepted = true;
        }
    }
}
