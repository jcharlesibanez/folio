import QtQuick

// Type a command. What fits is listed above as you go.
Item {
    id: con
    property bool open: false
    property var list: []
    property var past: []                        // what you ran, newest last
    property int back: 0
    property string wrong: ""
    signal did(string text)
    width: Math.min(600, parent ? parent.width - 40 : 600); height: 44
    opacity: open ? 1 : 0; visible: opacity > 0
    Behavior on opacity { NumberAnimation { duration: 140 } }

    function show() { input.text = ""; back = 0; wrong = ""; open = true; input.forceActiveFocus(); }
    function close() { open = false; parent.forceActiveFocus(); }

    // "/Dark  edges" means "dark others"
    function tidy(t) {
        t = t.trim().replace(/^[\/:]+\s*/, "").replace(/\s+/g, " ");
        return t.replace(/^(dark|light) (others?|edges?|sides?|rest|paper)$/i, "$1 others").replace(/^(dark|light) page$/i, "$1 pages").replace(/^(edges?|sides?|paper) /i, "others ").replace(/^search /i, "find ");
    }
    function parse(t) {
        t = tidy(t);
        const low = t.toLowerCase();
        for (const c of list) {
            if (low === c.name) return { command: c, rest: "" };
            if ((c.needs || c.may) && low.startsWith(c.name + " ")) return { command: c, rest: t.slice(c.name.length + 1) };
        }
        return null;
    }
    readonly property var fits: {
        const hit = parse(input.text);
        if (hit && hit.rest) return [hit.command];
        const words = tidy(input.text).toLowerCase().split(" ").filter(w => w);
        const near = c => words.every(w => c.name.split(" ").some(n => n.startsWith(w)));
        const some = list.filter(near);
        return hit ? [hit.command].concat(some.filter(c => c !== hit.command)) : some;
    }
    onFitsChanged: options.currentIndex = 0

    function complete() {
        const c = fits[options.currentIndex];
        if (c) input.text = c.name + (c.needs || c.may ? " " : "");
    }
    function run() {
        if (tidy(input.text) === "" && options.currentIndex === 0) { close(); return; }
        let hit = parse(input.text);
        // not a whole command yet, or you moved down the list: take the marked one
        if (!hit || (!hit.rest && options.currentIndex > 0)) {
            const c = fits[options.currentIndex];
            if (!c) { wrong = "There is no command “" + tidy(input.text) + "”"; return; }
            if (c.needs) { complete(); return; }
            hit = { command: c, rest: "" };
        }
        if (hit.command.needs && !hit.rest) { complete(); wrong = "Which " + hit.command.needs + "?"; return; }
        try {
            const said = hit.command.go(hit.rest), line = (hit.command.name + " " + hit.rest).trim();
            past = past.filter(p => p !== line).concat([line]).slice(-30);
            close();
            did(said);
        } catch (e) { wrong = String(e); }
    }

    component T: Text { color: "white"; elide: Text.ElideRight; font { family: "SF Pro Text"; pixelSize: 14 } }
    Rectangle {
        anchors { left: parent.left; right: parent.right; bottom: box.top; bottomMargin: 8 }
        height: options.height + 16
        visible: con.fits.length > 0 || con.wrong !== ""
        radius: 20; color: "#e60c0000"; border { width: 1; color: "red" }
        MouseArea { anchors.fill: parent }
        T { visible: con.wrong !== ""; x: 20; width: parent.width - 40; y: 8; height: 34; verticalAlignment: Text.AlignVCenter; text: con.wrong; color: "#ff8a8a" }
        ListView {
            id: options
            anchors { left: parent.left; right: parent.right; top: parent.top; margins: 8 }
            height: con.wrong !== "" ? 34 : Math.min(con.parent ? con.parent.height - 130 : 400, Math.min(9, count) * 34)
            visible: con.wrong === ""
            clip: true; model: con.fits; boundsBehavior: Flickable.StopAtBounds
            highlightMoveDuration: 80
            highlight: Rectangle { radius: 13; color: "#40ff0000"; border { width: 1; color: "red" } }
            delegate: Item {
                required property var modelData
                required property int index
                width: ListView.view.width; height: 34
                T { x: 12; width: 200; anchors.verticalCenter: parent.verticalCenter; textFormat: Text.StyledText
                    text: modelData.name + (modelData.needs || modelData.may ? "  <font color='#ff6a6a'>" + (modelData.needs || modelData.may) + "</font>" : "") }
                T { x: 216; width: parent.width - 228; anchors.verticalCenter: parent.verticalCenter; color: "#c79a9a"; font.pixelSize: 13; text: modelData.about }
                MouseArea { anchors.fill: parent; onClicked: { options.currentIndex = index; con.complete(); if (!modelData.needs) con.run(); } }
            }
        }
    }
    Rectangle {
        id: box
        anchors.fill: parent
        radius: 22; color: "#e60c0000"; border { width: 1; color: "red" }
        MouseArea { anchors.fill: parent; onPressed: input.forceActiveFocus() }
        T { id: mark; x: 20; anchors.verticalCenter: parent.verticalCenter; text: ":"; color: "#ff6a6a"; font.pixelSize: 16 }
        TextInput {
            id: input
            anchors { left: mark.right; leftMargin: 8; right: parent.right; rightMargin: 20; verticalCenter: parent.verticalCenter }
            clip: true; color: "white"; selectionColor: "red"; font { family: "SF Pro Text"; pixelSize: 15 }
            onTextChanged: con.wrong = ""
            Keys.onPressed: e => {
                e.accepted = true;
                if (e.key === Qt.Key_Escape) con.close();
                else if (e.key === Qt.Key_Return || e.key === Qt.Key_Enter) con.run();
                else if (e.key === Qt.Key_Tab) con.complete();
                else if (e.key === Qt.Key_Down) options.incrementCurrentIndex();
                else if (e.key === Qt.Key_Up) {
                    // from the top of the list, back through what you ran before
                    if (options.currentIndex > 0) options.decrementCurrentIndex();
                    else if (con.back < con.past.length) { con.back++; text = con.past[con.past.length - con.back]; }
                }
                else if (e.key === Qt.Key_Backspace && text === "") con.close();
                else e.accepted = false;
            }
        }
    }
}
