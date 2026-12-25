import QtQuick
import QtCore

// Everything about the room you can change, with its limits, plus the smoothed values the scene uses.
Item {
    id: st

    // What you asked for (saved between runs)
    property real lamp: 1
    property real warmth: 0.35
    property real windowGlow: 1
    property real ambient: 1
    property real zoom: 1
    property real yaw: 0
    property real pitch: -33.7
    property real seatX: 0
    property real seatY: 52
    property real seatZ: 66
    property real sway: 1

    // Zooming in heads for the book if you were looking roughly at it, otherwise for where you look.
    // Decided once, as the zoom leaves 1, so panning around afterwards is even.
    property vector3d book: Qt.vector3d(0, 1, 8)
    property vector3d gazePoint                   // kept up to date by the camera
    property real pullX: 0
    property real pullZ: 0
    // Where you are on the open book when leaning in, from the middle of it
    property real panX: 0
    property real panZ: 0
    property real lastZoom: 1
    property bool loaded: false
    onZoomChanged: {
        if (loaded && !switching && !reading && lastZoom <= 1.001 && zoom > 1.001) {
            const dx = book.x - gazePoint.x, dz = book.z - gazePoint.z, near = Math.hypot(dx, dz) < 30;
            pullX = near ? dx : 0;
            pullZ = near ? dz : 0;
        }
        lastZoom = zoom;
        remember();
    }

    // What is on screen right now, easing towards the above
    property int easeTime: 380
    component Ease: SmoothedAnimation { velocity: -1; duration: st.easeTime }
    readonly property alias now: shown
    QtObject {
        id: shown
        property real lamp: st.lamp;             Behavior on lamp { Ease {} }
        property real warmth: st.warmth;         Behavior on warmth { Ease {} }
        property real windowGlow: st.windowGlow; Behavior on windowGlow { Ease {} }
        property real ambient: st.ambient;       Behavior on ambient { Ease {} }
        property real zoom: st.zoom;             Behavior on zoom { Ease {} }
        property real yaw: st.yaw;               Behavior on yaw { Ease {} }
        property real pitch: st.pitch;           Behavior on pitch { Ease {} }
        property real seatX: st.seatX;           Behavior on seatX { Ease {} }
        property real seatY: st.seatY;           Behavior on seatY { Ease {} }
        property real seatZ: st.seatZ;           Behavior on seatZ { Ease {} }
        property real panX: st.panX;             Behavior on panX { Ease {} }
        property real panZ: st.panZ;             Behavior on panZ { Ease {} }
        property real sway: st.sway
        property real reading: st.reading ? 1 : 0; Behavior on reading { NumberAnimation { duration: 1150; easing.type: Easing.InOutCubic } }
    }

    Settings {
        location: stateFile
        category: "room"
        property alias lamp: st.lamp
        property alias warmth: st.warmth
        property alias windowGlow: st.windowGlow
        property alias ambient: st.ambient
        property alias sway: st.sway
    }
    // Where you sit at the desk. Reading has a seat of its own, worked out from the size of the book, so only
    // how far you have moved away from that is remembered.
    Settings {
        id: desk
        location: stateFile
        category: "room"
        property real zoom: 1
        property real yaw: 0
        property real pitch: -33.7
        property real seatX: 0
        property real seatY: 52
        property real seatZ: 66
        property real pullX: 0
        property real pullZ: 0
        property string reading: "{}"
    }
    readonly property var placeKeys: ["yaw", "pitch", "seatX", "seatY", "seatZ"]
    property bool reading: false
    property var readingSeat: ({ yaw: 0, pitch: -64, seatX: 0, seatY: 45, seatZ: 30 })
    property bool switching: false
    function remember() {
        if (!loaded || switching) return;
        if (!reading) { for (const k of placeKeys.concat(["zoom", "pullX", "pullZ"])) desk[k] = st[k]; return; }
        const d = {};
        for (const k of placeKeys) if (Math.abs(st[k] - readingSeat[k]) > 0.01) d[k] = +(st[k] - readingSeat[k]).toFixed(2);
        desk.reading = JSON.stringify(d);
    }
    onYawChanged: remember()
    onPitchChanged: remember()
    onSeatXChanged: remember()
    onSeatYChanged: remember()
    onSeatZChanged: remember()
    onPullXChanged: remember()
    onPullZChanged: remember()

    Timer { id: settle; interval: 1300; onTriggered: st.easeTime = 380 }
    function toReading(seat) {
        let d = {};
        try { d = JSON.parse(desk.reading) || {}; } catch (e) {}
        switching = true;
        if (!reading) { easeTime = 1150; settle.restart(); zoom = 1; pullX = pullZ = panX = panZ = 0; }
        reading = true;
        readingSeat = seat;
        for (const k of placeKeys) set(k, seat[k] + (Number.isFinite(d[k]) ? d[k] : 0));
        switching = false;
    }
    function toDesk() {
        if (!reading) return;
        switching = true;
        easeTime = 1150; settle.restart();
        reading = false;
        for (const k of placeKeys.concat(["zoom", "pullX", "pullZ"])) st[k] = desk[k];
        panX = panZ = 0;
        switching = false;
    }

    // A hand-edited or damaged file must not leave you staring into a wall
    Component.onCompleted: {
        for (const k of ["pullX", "pullZ"]) st[k] = Number.isFinite(desk[k]) ? Math.max(-60, Math.min(60, desk[k])) : 0;
        for (const s of list) set(s.key, desk[s.key] !== undefined ? desk[s.key] : st[s.key]);
        Qt.callLater(() => { loaded = true; });
    }

    function pct(v) { return Math.round(v * 100) + "%"; }
    function side(v, unit, neg, pos) { const n = Math.round(Math.abs(v)); return n === 0 ? "centre" : n + unit + " " + (v < 0 ? neg : pos); }

    // step = one tap; holding a key moves about ten steps a second
    readonly property var list: [
        { key: "lamp",       label: "Lamp",             keys: "[  ]",      min: 0,    max: 2,   step: 0.05, def: 1,     fmt: pct },
        { key: "warmth",     label: "Lamp warmth",      keys: ",  .",      min: 0,    max: 1,   step: 0.05, def: 0.35,  fmt: pct },
        { key: "windowGlow", label: "Window glow",      keys: "{  }",      min: 0,    max: 2,   step: 0.05, def: 1,     fmt: pct },
        { key: "ambient",    label: "Room light",       keys: "<  >",      min: 0,    max: 3,   step: 0.05, def: 1,     fmt: pct },
        { key: "zoom",       label: "Zoom",             keys: "−  +",      min: 1,    max: 6,   step: 0.12, def: 1,     fmt: v => v.toFixed(1) + "×" },
        { key: "yaw",        label: "Look left, right", keys: "←  →",      min: -45,  max: 45,  step: 2,    def: 0,     fmt: v => side(v, "°", "left", "right") },
        { key: "pitch",      label: "Look down, up",    keys: "↓  ↑",      min: -85,  max: 12,  step: 2,    def: -33.7, fmt: v => side(v, "°", "down", "up") },
        { key: "seatX",      label: "Seat left, right", keys: "Shift ← →", min: -60,  max: 60,  step: 2,    def: 0,     fmt: v => side(v, " cm", "left", "right") },
        { key: "seatZ",      label: "Seat in, out",     keys: "Shift ↑ ↓", min: 14,   max: 105, step: 2,    def: 66, readMin: -30, readMax: 160,    fmt: v => Math.round(v) + " cm away" },
        { key: "seatY",      label: "Seat down, up",    keys: "PgDn PgUp", min: 10,   max: 95,  step: 2,    def: 52, readMin: 10, readMax: 170,    fmt: v => Math.round(v) + " cm high" },
        { key: "sway",       label: "Follow the mouse", keys: "",          min: 0,    max: 2,   step: 0.1,  def: 1,     fmt: v => v < 0.01 ? "off" : pct(v) }
    ]
    function info(key) { return list.find(s => s.key === key); }

    function set(key, v) {
        const s = info(key);
        const lo = reading && s.readMin !== undefined ? s.readMin : s.min, hi = reading && s.readMax !== undefined ? s.readMax : s.max;
        st[key] = Math.max(lo, Math.min(hi, Number.isFinite(v) ? v : usual(key)));
    }
    // steps may be a fraction while a key is held
    function nudge(key, steps) {
        const s = info(key);
        if (key === "zoom") return set(key, zoom * Math.pow(1 + s.step, steps));
        const fine = key === "yaw" || key === "pitch" ? 1 / zoom : 1;      // gentler when close up
        set(key, st[key] + steps * s.step * fine);
    }
    function usual(key) { return reading && readingSeat[key] !== undefined ? readingSeat[key] : info(key).def; }
    function reset(key) { st[key] = usual(key); }
    function resetView() { for (const k of ["zoom", "yaw", "pitch", "seatX", "seatY", "seatZ"]) reset(k); panX = panZ = 0; viewIndex = 0; }
    function resetAll() { for (const s of list) reset(s.key); panX = panZ = 0; viewIndex = 0; }

    readonly property var deskViews: [
        { name: "Your seat",      zoom: 1, yaw: 0,   pitch: -33.7, seatX: 0,   seatY: 52, seatZ: 66 },
        { name: "Over the book",  zoom: 1, yaw: 0,   pitch: -80,   seatX: 0,   seatY: 40, seatZ: 15 },
        { name: "Chin on the desk", zoom: 1, yaw: 23, pitch: -31,  seatX: -14, seatY: 17, seatZ: 36 },
        { name: "Out of the window", zoom: 1, yaw: 4, pitch: -6,   seatX: 4,   seatY: 40, seatZ: 40 }
    ]
    readonly property var readingViews: [
        Object.assign({ name: "Reading", zoom: 1 }, readingSeat),
        { name: "Leaning back", zoom: 1, yaw: 0,  pitch: -46,  seatX: 0,   seatY: 46, seatZ: 54 },
        { name: "Beside the book", zoom: 1, yaw: -27, pitch: -29, seatX: 24, seatY: 24, seatZ: 47 }
    ]
    readonly property var views: reading ? readingViews : deskViews
    onReadingChanged: viewIndex = 0
    property int viewIndex: 0
    function nextView() {
        viewIndex = (viewIndex + 1) % views.length;
        const v = views[viewIndex];
        for (const k of ["zoom", "yaw", "pitch", "seatX", "seatY", "seatZ"]) st[k] = v[k];
        panX = panZ = 0;
        return v.name;
    }
}
