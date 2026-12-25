import QtQuick

// The settings list. Drive it with hjkl or drag the sliders.
Rectangle {
    id: panel
    required property var room
    property bool open: false
    property int current: 0
    readonly property string currentKey: room.list[current].key

    width: 480
    height: Math.min(col.implicitHeight + 36, parent ? parent.height - 24 : 9999)
    clip: true
    radius: 20
    color: "#d90c0000"
    border { width: 1; color: "red" }
    opacity: open ? 1 : 0
    visible: opacity > 0
    transform: Translate { x: panel.open ? 0 : 24; Behavior on x { NumberAnimation { duration: 220; easing.type: Easing.OutQuint } } }
    Behavior on opacity { NumberAnimation { duration: 180 } }

    function move(d) { current = (current + d + room.list.length) % room.list.length; }

    component T: Text { color: "white"; font { family: "SF Pro Text"; pixelSize: 14; features: ({ "tnum": 1 }) } }

    MouseArea { anchors.fill: parent; onWheel: e => e.accepted = true }     // keep clicks off the desk behind

    Column {
        id: col
        anchors { fill: parent; margins: 18 }
        T { text: "Room"; font.bold: true; font.pixelSize: 16; leftPadding: 12; bottomPadding: 10 }
        Repeater {
            model: panel.room.list
            Rectangle {
                id: row
                required property var modelData
                required property int index
                readonly property bool sel: panel.current === index
                readonly property real value: panel.room[modelData.key]
                width: col.width; height: 40
                radius: 14
                color: sel ? "#40ff0000" : "transparent"
                border { width: 1; color: sel ? "red" : "transparent" }
                T { x: 12; anchors.verticalCenter: parent.verticalCenter; text: row.modelData.label; font.bold: row.sel }
                T { x: 146; width: 84; anchors.verticalCenter: parent.verticalCenter; horizontalAlignment: Text.AlignRight
                    text: row.modelData.keys; color: "#c79a9a"; font.pixelSize: 12 }
                Item {
                    id: bar
                    x: 246; width: 92; height: parent.height
                    readonly property real at: (row.value - row.modelData.min) / (row.modelData.max - row.modelData.min)
                    Rectangle { width: parent.width; height: 4; radius: 2; color: "#55ff0000"; anchors.verticalCenter: parent.verticalCenter }
                    Rectangle { width: parent.width * bar.at; height: 4; radius: 2; color: "red"; anchors.verticalCenter: parent.verticalCenter }
                    Rectangle { x: parent.width * bar.at - 6; width: 12; height: 12; radius: 6; color: row.sel ? "white" : "#ff5050"; anchors.verticalCenter: parent.verticalCenter }
                }
                T { x: 350; anchors.verticalCenter: parent.verticalCenter; text: row.modelData.fmt(row.value) }
                MouseArea {
                    anchors.fill: parent
                    function drag(mx) { panel.room.set(row.modelData.key, row.modelData.min + (mx - bar.x) / bar.width * (row.modelData.max - row.modelData.min)); }
                    onPressed: e => { panel.current = row.index; if (e.x > bar.x - 10 && e.x < bar.x + bar.width + 10) drag(e.x); }
                    onPositionChanged: e => { if (pressedInBar) drag(e.x); }
                    property bool pressedInBar: false
                    onPressedChanged: pressedInBar = pressed && mouseX > bar.x - 10 && mouseX < bar.x + bar.width + 10
                }
            }
        }
        T { topPadding: 12; leftPadding: 12; color: "#c79a9a"; font.pixelSize: 12; lineHeight: 1.35
            text: "j k  choose     h l  change (hold for more)     Backspace  reset one\nR  reset everything     Tab  close" }
        T { leftPadding: 12; color: "#c79a9a"; font.pixelSize: 12; lineHeight: 1.35
            text: "Any time:   v  next view     0  back to your seat     ?  all keys" }
    }
}
