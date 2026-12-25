import QtQuick

// Every key, for when you forget one
Rectangle {
    id: panel
    property bool open: false
    width: 1130; scale: Math.min(1, parent ? Math.min((parent.width - 30) / width, (parent.height - 30) / height) : 1); height: row.implicitHeight + 56
    radius: 20; color: "#e60c0000"; border { width: 1; color: "red" }
    opacity: open ? 1 : 0; visible: opacity > 0
    Behavior on opacity { NumberAnimation { duration: 160 } }
    MouseArea { anchors.fill: parent; onClicked: panel.open = false }
    component T: Text { color: "white"; font { family: "SF Pro Text"; pixelSize: 13 } }
    component Section: Column {
        id: section
        property string name
        property var keys: []
        spacing: 7
        T { text: section.name; font.bold: true; font.pixelSize: 16; bottomPadding: 6 }
        Repeater {
            model: section.keys
            Row {
                required property var modelData
                spacing: 14
                T { width: 92; horizontalAlignment: Text.AlignRight; text: modelData[0]; color: "#ff6a6a" }
                T { text: modelData[1] }
            }
        }
    }
    Row {
        id: row
        anchors { left: parent.left; right: parent.right; top: parent.top; margins: 28 }
        spacing: 26
        readonly property real col: (width - 3 * spacing) / 4
        Section { name: "Desk"; width: row.col; keys: [["h j k l", "choose a book"], ["Enter", "open it"], ["o", "add a PDF"], ["x", "take it off the desk"], ["u", "put it back"], ["q", "quit"], ["", ""], ["click", "choose, then open"], ["drop a file", "add a PDF"]] }
        Section { name: "Book"; width: row.col; keys: [["h  l", "turn (hold for more)"], ["j  k", "next, previous chapter"], ["g g   G", "first, last page"], ["1 2 g", "go to page 12"], ["/", "search"], ["n  N", "next, previous match"], ["i", "swap light and dark"], ["q   Esc", "back to the desk"], ["", ""], ["drag", "turn a page by hand"], ["scroll", "turn pages"]] }
        Section { name: "Up close"; width: row.col; keys: [["−  +", "lean in, out"], ["h j k l", "move around the page"], ["H J K L", "turn, change chapter"], ["s", "one page at a time"], ["0", "whole spread"], ["", ""], ["double click", "lean in there, or out"], ["Ctrl scroll", "lean in at the pointer"], ["drag, scroll", "move the page"]] }
        Section { name: "Room"; width: row.col; keys: [["Tab", "all settings"], ["[  ]", "lamp"], [",  .", "warmth"], ["{  }", "window glow"], ["<  >", "room light"], ["arrows", "look around"], ["Shift arrows", "move your seat"], ["PgUp PgDn", "seat height"], ["v", "next seat"], ["0", "back to your seat"], ["", ""], [":   ;", "console"], ["?   F1", "this list"]] }
    }
}
