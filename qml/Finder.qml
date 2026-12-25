import QtQuick

// Pick a PDF from your home folder by typing part of its name
Rectangle {
    id: finder
    property bool open: false
    property var files: []
    property bool looking: false
    signal picked(string path)
    function show() { open = true; looking = true; input.text = ""; list.currentIndex = 0; library.lookForPdfs(); input.forceActiveFocus(); }
    function close() { open = false; parent.forceActiveFocus(); }
    readonly property bool typedPath: /^[~\/]/.test(input.text)
    readonly property var shown: {
        if (typedPath) return [{ path: input.text.replace(/^~/, homeDir), name: input.text, folder: "Open this path", when: "" }];
        const words = input.text.toLowerCase().split(/\s+/).filter(w => w);
        return files.filter(f => { const t = (f.name + " " + f.folder).toLowerCase(); return words.every(w => t.includes(w)); });
    }
    onShownChanged: list.currentIndex = 0
    Connections { target: library; function onPdfsFound(found) { finder.files = found; finder.looking = false; } }

    width: Math.min(640, parent ? parent.width - 40 : 640); height: Math.min(520, parent ? parent.height - 40 : 520)
    radius: 20; color: "#e60c0000"; border { width: 1; color: "red" }
    opacity: open ? 1 : 0; visible: opacity > 0; clip: true
    Behavior on opacity { NumberAnimation { duration: 160 } }
    MouseArea { anchors.fill: parent; onWheel: e => e.accepted = true }
    component T: Text { color: "white"; elide: Text.ElideMiddle; font { family: "SF Pro Text"; pixelSize: 14; features: ({ "tnum": 1 }) } }

    T { id: heading; x: 24; y: 20; text: "Put a PDF on the desk"; font.bold: true; font.pixelSize: 16 }
    Rectangle {
        id: box
        anchors { left: parent.left; right: parent.right; top: heading.bottom; margins: 18; topMargin: 12 }
        height: 40; radius: 14; color: "#40ff0000"; border { width: 1; color: "red" }
        TextInput {
            id: input
            anchors { fill: parent; leftMargin: 14; rightMargin: 14 }
            verticalAlignment: TextInput.AlignVCenter; clip: true
            color: "white"; selectionColor: "red"; font { family: "SF Pro Text"; pixelSize: 15 }
            Keys.onPressed: e => {
                const ctrl = e.modifiers & Qt.ControlModifier;
                e.accepted = true;
                if (e.key === Qt.Key_Escape) finder.close();
                else if (e.key === Qt.Key_Down || e.key === Qt.Key_Tab || (ctrl && (e.key === Qt.Key_J || e.key === Qt.Key_N))) list.incrementCurrentIndex();
                else if (e.key === Qt.Key_Up || e.key === Qt.Key_Backtab || (ctrl && (e.key === Qt.Key_K || e.key === Qt.Key_P))) list.decrementCurrentIndex();
                else if (e.key === Qt.Key_Return || e.key === Qt.Key_Enter) finder.take(list.currentIndex);
                else e.accepted = false;
            }
        }
        T { x: 14; anchors.verticalCenter: parent.verticalCenter; visible: input.text === ""; color: "#c79a9a"; text: "Type part of its name, or a path" }
    }
    function take(k) { const f = shown[k]; if (!f) return; close(); picked(f.path); }
    ListView {
        id: list
        anchors { left: parent.left; right: parent.right; top: box.bottom; bottom: hint.top; margins: 18; topMargin: 10; bottomMargin: 8 }
        clip: true; model: finder.shown; boundsBehavior: Flickable.StopAtBounds
        highlightMoveDuration: 90
        highlight: Rectangle { radius: 14; color: "#40ff0000"; border { width: 1; color: "red" } }
        delegate: Item {
            required property var modelData
            required property int index
            width: ListView.view.width; height: 48
            T { x: 14; y: 7; width: parent.width - 130; text: modelData.name; font.bold: parent.ListView.isCurrentItem }
            T { x: 14; y: 26; width: parent.width - 130; text: modelData.folder; color: "#c79a9a"; font.pixelSize: 12 }
            T { anchors { right: parent.right; rightMargin: 14; verticalCenter: parent.verticalCenter } text: modelData.when; color: "#c79a9a"; font.pixelSize: 12 }
            MouseArea { anchors.fill: parent; onClicked: finder.take(index) }
        }
    }
    T { anchors.centerIn: list; visible: finder.shown.length === 0; color: "#c79a9a"; text: finder.looking ? "Looking…" : "No PDF matches" }
    T { id: hint; anchors { left: parent.left; bottom: parent.bottom; leftMargin: 32; bottomMargin: 16 } color: "#c79a9a"; font.pixelSize: 12
        text: "↑ ↓  choose      Enter  open      Esc  cancel      You can also drop files on the window" }
}
