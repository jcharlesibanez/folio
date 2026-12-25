import QtQuick
import QtQuick3D
import Folio 1.0

// A book on the desk. Yours lies on the mat in front of you; the rest wait in piles below the window.
Book {
    id: b
    required path
    required title
    required error
    required pages
    required pageCm
    required property int index
    required property int pile
    required property bool locked
    required property var shelf                  // the Repeater3D holding all of them
    readonly property bool chosen: library.selected === path

    // Changes made in the console, kept with your place: { others, cover, ribbon }
    property var look: ({})
    Component.onCompleted: look = library.place(path).look || {}
    function dyed(name, usual) { try { return look[name] ? Qt.color(look[name]) : usual; } catch (e) { return usual; } }
    darkPaper: look.others === "dark"
    edgeDye: look.others === "dark" ? "white" : dyed("others", "white")
    ribbon: dyed("ribbon", "#a80808")
    cloth: dyed("cover", ["#8a0b0b", "#5c0a0c", "#1c0b0b", "#a31414", "#3d0a10"][quirk % 5])
    coverPixels: chosen ? 1600 : 640

    // 0 in its pile, 1 on the mat
    property real out: chosen ? 1 : 0
    property bool arriving: false
    onChosenChanged: arriving = chosen
    Behavior on out { NumberAnimation { duration: 780; easing.type: Easing.InOutSine } }
    // sliding away for good
    property bool leaving: false
    property real gone: leaving ? 1 : 0
    Behavior on gone { NumberAnimation { duration: 420; easing.type: Easing.InQuad } }
    signal left()
    onGoneChanged: if (gone === 1) left()

    function smooth(a, b, x) { x = Math.max(0, Math.min(1, (x - a) / (b - a))); return x * x * (3 - 2 * x); }
    function mix(a, b, t) { return a + (b - a) * t; }

    // The gap in the pile closes after a book has slid out, and opens before it slides back in
    readonly property real presence: 1 - smooth(0.42, 0.72, out)
    readonly property real under: {
        let y = 0;
        for (let k = 0; k < index && k < shelf.count; ++k) {
            const o = shelf.objectAt(k);
            if (o && o !== b && o.pile === pile) y += (o.thick + 0.03) * o.presence;
        }
        return y;
    }
    // Nobody stacks books perfectly
    readonly property int quirk: { let n = 7; for (let k = 0; k < path.length; ++k) n = (n * 31 + path.charCodeAt(k)) % 9973; return n; }
    readonly property bool wide: w > 25          // lies sideways in the pile
    readonly property real pileTurn: (wide ? 90 : 0) + (quirk % 100) / 100 * 11 - 5.5
    readonly property real pileX: [-31, -5, 21][pile] + (quirk % 37) / 37 * 1.6 - 0.8
    readonly property real pileZ: -34 + (quirk % 23) / 23 * 1.8 - 0.9

    // Closed, it sits squared up in the middle of the mat; opening slides it across so the spine is in front of you
    readonly property real o: openness
    readonly property real turned: mix(pileTurn, 5 * (1 - o), smooth(0.2, 1, out))
    readonly property real shift: -w / 2 * (1 - o)
    readonly property real rad: turned * Math.PI / 180
    position: Qt.vector3d(
        mix(pileX, 0, smooth(0.25, 1, out)) + shift * Math.cos(rad) + gone * 95,
        mix(under, 0.31, smooth(0.35, 1, out)) + (arriving ? 9 : 0) * Math.sin(Math.PI * smooth(0.3, 1, out)) + gone * 6,
        mix(pileZ, 8, smooth(0, 0.8, out)) - shift * Math.sin(rad))
    eulerRotation.y: turned
}
