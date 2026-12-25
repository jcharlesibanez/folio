import QtQuick
import QtQuick3D
import QtQuick3D.Helpers
import QtMultimedia
import QtQuick.Shapes
import Folio 1.0

Item {
    id: root
    focus: true
    signal titleWanted(string text)
    // The book in front of you; `nobody` stands in when the desk is empty
    readonly property var book: {
        for (let k = 0; k < books.count; ++k) { const b = books.objectAt(k); if (b && b.path === library.selected) return b; }
        return nobody;
    }
    readonly property bool hasBook: book !== nobody
    property bool live: true
    property real fov: 47
    property real quality: 1          // 0 = light, 1 = full
    readonly property alias room: room
    RoomState { id: room }

    // Slight head movement with the mouse
    property real mx: 0; property real my: 0
    HoverHandler { onPointChanged: { root.mx = point.position.x / root.width - 0.5; root.my = point.position.y / root.height - 0.5; } }
    Behavior on mx { SmoothedAnimation { velocity: -1; duration: 900 } }
    Behavior on my { SmoothedAnimation { velocity: -1; duration: 900 } }

    // The live wallpaper, drawn only onto the plane outside the window
    VideoOutput { id: video; width: 1920; height: 1200; visible: false; layer.enabled: true }
    MediaPlayer {
        id: player
        readonly property bool showing: root.live && hasVideo && error === MediaPlayer.NoError && position > 0
        source: root.live ? "file://" + homeDir + "/Videos/Wallpapers/current" : ""
        videoOutput: video
        loops: MediaPlayer.Infinite
        onSourceChanged: if (root.live) play()
        Component.onCompleted: if (root.live) play()
    }

    property bool lampShadow: true
    property int tone: SceneEnvironment.TonemapModeAces
    property real expo: 1
    property real white: 1.6
    property real sbias: 1.05
    property real cone: 146
    property real sfar: 500
    property real spcf: 0.8
    property real yaw: 0
    readonly property real probe: 1.6 * room.now.ambient
    readonly property real fill: 0.15 * room.now.ambient
    readonly property real bounce: 0.22
    readonly property real redLight: 1.5 * room.now.windowGlow
    readonly property real lampPower: room.now.lamp
    property bool ao: true
    View3D {
        id: view
        anchors.fill: parent
        camera: cam
        environment: ExtendedSceneEnvironment {
            backgroundMode: SceneEnvironment.Color
            clearColor: "#050101"
            lightProbe: Texture { source: Qt.resolvedUrl("../assets/tex/room.hdr") }
            probeExposure: root.probe
            probeOrientation: Qt.vector3d(0, root.yaw, 0)
            antialiasingMode: SceneEnvironment.MSAA
            antialiasingQuality: root.quality > 0 ? SceneEnvironment.VeryHigh : SceneEnvironment.Medium
            specularAAEnabled: true
            tonemapMode: root.tone
            exposure: root.expo; whitePoint: root.white
            ditheringEnabled: true
            aoEnabled: root.ao; aoStrength: 55; aoDistance: 5; aoSoftness: 45; aoSampleRate: 4; aoDither: false
            glowEnabled: true
            glowQualityHigh: true; glowUseBicubicUpscale: true
            glowStrength: 0.8; glowIntensity: 0.4; glowBloom: 0.0
            glowHDRMinimumValue: 1.5; glowHDRMaximumValue: 8
            glowLevel: ExtendedSceneEnvironment.GlowLevel.Two | ExtendedSceneEnvironment.GlowLevel.Three | ExtendedSceneEnvironment.GlowLevel.Four | ExtendedSceneEnvironment.GlowLevel.Five | ExtendedSceneEnvironment.GlowLevel.Six
            depthOfFieldEnabled: root.quality > 0
            depthOfFieldFocusDistance: cam.position.minus(cam.target).length() * (1 - cam.r) + cam.distance * cam.r
            depthOfFieldFocusRange: 62
            depthOfFieldBlurAmount: 3
        }

        PerspectiveCamera {
            id: cam
            clipNear: 2; clipFar: 700
            fieldOfView: root.fov + (root.readFov - 47) * room.now.reading
            readonly property vector3d seat: Qt.vector3d(room.now.seatX, room.now.seatY, room.now.seatZ)
            readonly property vector3d gaze: {
                const y = room.now.yaw * Math.PI / 180, p = room.now.pitch * Math.PI / 180;
                return Qt.vector3d(Math.sin(y) * Math.cos(p), Math.sin(p), -Math.cos(y) * Math.cos(p));
            }
            // How far away the thing you are looking at is: the desk or the wall
            readonly property real surface: 1 + (root.pageY - 1) * room.now.reading
            readonly property real reach: Math.max(8, Math.min(gaze.y < -0.01 ? (surface - seat.y) / gaze.y : 1e6, gaze.z < -0.01 ? (-60 - seat.z) / gaze.z : 1e6))
            // The same once you have settled into your reading seat, whatever is still moving
            readonly property real seatReach: { const p = room.pitch * Math.PI / 180; return Math.max(8, Math.min(200, p < -0.02 ? (root.pageY - room.seatY) / Math.sin(p) : 200)); }
            // Zooming leans your head towards it
            readonly property real lean: 1 - 1 / room.now.zoom
            readonly property vector3d looking: seat.plus(gaze.times(reach))
            onLookingChanged: room.gazePoint = looking
            readonly property vector3d target: looking.plus(Qt.vector3d(room.pullX, 0, room.pullZ).times(lean))
            readonly property real swing: room.now.sway / room.now.zoom
            readonly property vector3d deskPos: seat.plus(target.minus(seat).times(lean)).plus(Qt.vector3d(root.mx * 7 * swing, -root.my * 4 * swing, 0))
            readonly property vector3d deskDir: target.minus(deskPos).normalized()

            // Reading: the page tips towards you as you lean in, until you look at it straight on
            readonly property real r: room.now.reading
            readonly property real square: { const t = Math.max(0, Math.min(1, (room.now.zoom - 1) / 1.2)); return t * t * (3 - 2 * t); }
            readonly property real readPitch: room.now.pitch + (-89 - room.now.pitch) * square * (room.now.pitch < -50 ? 1 : 0.6)
            readonly property vector3d readDir: {
                const y = room.now.yaw * Math.PI / 180, p = readPitch * Math.PI / 180;
                return Qt.vector3d(Math.sin(y) * Math.cos(p), Math.sin(p), -Math.cos(y) * Math.cos(p));
            }
            readonly property real distance: reach / room.now.zoom
            readonly property vector3d readTarget: looking.plus(Qt.vector3d(root.clampPan(room.now.panX, "x"), 0, root.clampPan(room.now.panZ, "z")))
            readonly property vector3d readPos: readTarget.minus(readDir.times(distance)).plus(Qt.vector3d(root.mx * 1.6 * swing, 0, root.my * 1.0 * swing))

            position: deskPos.times(1 - r).plus(readPos.times(r))
            eulerRotation: {
                const d = deskDir, deg = 180 / Math.PI;
                return Qt.vector3d(Math.asin(d.y) * deg * (1 - r) + readPitch * r, -Math.atan2(d.x, -d.z) * deg * (1 - r) - room.now.yaw * r, 0);
            }
            Component.onCompleted: room.gazePoint = looking
        }

        // Red light coming in from the window
        SpotLight {
            position: Qt.vector3d(16, 62, -84)
            eulerRotation: Qt.vector3d(-38, 176, 0)
            color: "#ff2413"; brightness: root.redLight
            coneAngle: 110; innerConeAngle: 40
            castsShadow: true; shadowMapQuality: Light.ShadowMapQualityHigh; shadowMapFar: 600; use32BitShadowmap: true
            softShadowQuality: Light.PCF32; pcfFactor: 5; shadowBias: 1.2
        }
        // Lamplight bouncing back up off the pages and the desk
        PointLight { position: Qt.vector3d(-2, 15, 2); color: "#ff8a55"; brightness: root.bounce * root.lampPower; quadraticFade: 2.2 }
        // Light leaking out of the top of the shade onto the wall
        PointLight { position: Qt.vector3d(-40, 44, -42); color: "#ff7a48"; brightness: 0.35 * root.lampPower; quadraticFade: 3 }
        // Faint fill from behind you, so shadows are not dead black
        DirectionalLight { eulerRotation: Qt.vector3d(-50, 28, 0); color: "#ffd6c6"; brightness: root.fill }

        // Desk
        Model {
            y: -2.2; z: -9
            geometry: RoundedBox { size: Qt.vector3d(196, 4.4, 100); radius: 0.9; segments: 6; texSize: 150 }
            materials: PrincipledMaterial {
                baseColorMap: Tex { file: "desk.jpg" }
                normalMap: Tex { file: "dark_wood_nor.jpg" }
                normalStrength: 0.55
                roughnessMap: Tex { file: "dark_wood_rough.jpg" }
                roughness: 0.75
                clearcoatAmount: 0.75
                clearcoatRoughnessAmount: 0.30
                clearcoatRoughnessMap: Tex { file: "smudge.png"; tile: 2.2 }
            }
        }
        // Leather mat
        Model {
            y: 0.14; z: 9
            geometry: RoundedBox { size: Qt.vector3d(74, 0.34, 46); radius: 0.16; segments: 4; texSize: 34 }
            materials: PrincipledMaterial {
                baseColor: "#5a2422"
                baseColorMap: Tex { file: "leather_grey.jpg" }
                normalMap: Tex { file: "leather_red_03_nor.jpg" }
                normalStrength: 0.9
                roughness: 0.78
                specularAmount: 0.35
            }
        }
        Model {
            y: 0.31; z: 9
            geometry: Stitches { size: Qt.vector2d(72, 44); corner: 1.2; pitch: 0.75; thread: 0.07 }
            materials: PrincipledMaterial { baseColor: "#e01010"; roughness: 0.6; emissiveFactor: Qt.vector3d(0.05, 0, 0) }
        }

        Room { glow: room.now.windowGlow; videoItem: player.showing ? video : null }
        Lamp { sbias: root.sbias; cone: root.cone; sfar: root.sfar; spcf: root.spcf; shadows: root.lampShadow; power: root.lampPower; warmth: room.now.warmth; position: Qt.vector3d(-54, 0, -24) }
        Props { bookWidth: root.book.w }
        Repeater3D {
            id: books
            model: library
            DeskBook { shelf: books; onLeft: library.remove(path) }
        }
        Book { id: nobody; visible: false }
    }

    // Soft vignette
    Shape {
        anchors.fill: parent
        opacity: 1 - 0.85 * cam.square * cam.r
        ShapePath {
            strokeWidth: -1
            PathRectangle { width: root.width; height: root.height }
            fillGradient: RadialGradient {
                centerX: root.width / 2; centerY: root.height * 0.54; focalX: centerX; focalY: centerY
                centerRadius: Math.hypot(root.width, root.height) * 0.56
                GradientStop { position: 0.380; color: "#00070000" }
                GradientStop { position: 0.469; color: "#06070000" }
                GradientStop { position: 0.557; color: "#16070000" }
                GradientStop { position: 0.646; color: "#2d070000" }
                GradientStop { position: 0.734; color: "#4b070000" }
                GradientStop { position: 0.823; color: "#6c070000" }
                GradientStop { position: 0.911; color: "#8e070000" }
                GradientStop { position: 1.000; color: "#b0070000" }
            }
        }
    }

    // ---- the open book ----
    readonly property real readFov: 34
    readonly property vector3d bookAt: Qt.vector3d(0, 0.31, 8)          // where the spine lies when it is open
    readonly property real pageY: bookAt.y + 0.3 + book.block * 0.6
    readonly property real tanH: Math.tan(readFov * Math.PI / 360)       // half the view, as height over distance
    readonly property real aspect: width / Math.max(1, height)

    // The closest seat that still shows the whole spread
    function readingSeat() {
        const p = 64 * Math.PI / 180, c = Math.cos(p), s = Math.sin(p);
        const halfW = book.w + 0.9, halfH = book.h / 2 + 0.9;
        const fits = d => {
            for (const z of [-halfH, halfH]) {
                const away = d - z * c;                                 // the near edge is closer to you, so it looks bigger
                if (halfW / away > tanH * aspect || Math.abs(z) * s / away > tanH) return false;
            }
            return true;
        };
        let d = 20;
        while (d < 170 && !fits(d)) d += 0.5;
        return { yaw: 0, pitch: -64, seatX: 0, seatY: pageY + d * s, seatZ: bookAt.z + d * c };
    }
    // Keep the page from sliding out of sight
    function clampPan(v, axis) {
        const half = tanH * cam.distance * (axis === "x" ? aspect : 1);
        const edge = Math.max(0, (axis === "x" ? book.w : book.h / 2) + 0.7 - half);
        return Math.max(-edge, Math.min(edge, v));
    }
    PdfText {
        id: text
        path: root.book.live && !root.book.error ? root.book.path : ""
        onFound: root.showHit()
        onFinished: if (count === 0) toast.show("“" + query + "” is not in this book"); else if (current >= 0) toast.show(root.hitLabel())
    }
    function openTheBook() {
        if (book.wantOpen || !hasBook || book.leaving) return;
        if (book.error) {
            if (book.locked) prompt.ask("Password", true, pw => {
                if (library.unlock(book.path, pw)) Qt.callLater(openTheBook); else toast.show("That is not the password");
            });
            else toast.show(book.error);
            return;
        }
        const was = library.place(book.path);
        restoring = true;
        book.model.jump(Math.min(Math.max(0, was.sheet || 0), Math.floor(book.pages / 2)));
        book.dark = was.dark === true;
        book.text = text;
        book.wantOpen = true;
        single = false;
        side = was.side === 1 || !book.leftPage ? 1 : -1;
        room.toReading(readingSeat());
        if (was.single === true) { onePage(false); room.panZ = keepPan(+was.panZ || 0, "z"); }
        else if (was.zoom > 1.02) { room.zoom = Math.min(6, was.zoom); room.panX = keepPan(+was.panX || 0, "x"); room.panZ = keepPan(+was.panZ || 0, "z"); }
        restoring = false;
        toast.show(book.goal > 0 ? pageLabel() + "      ?   keys" : "h  l   turn pages      + −   lean in      ?   all keys");
        toast.stay(3500);
    }
    function closeTheBook() {
        pending = ""; later = null;
        if (!book.wantOpen) return;
        savePlace();
        text.clear();
        book.model.letGo(0);
        book.wantOpen = false;
        single = false;
        count = "";
        room.toDesk();
    }
    onAspectChanged: if (book.wantOpen) { room.toReading(readingSeat()); if (single) onePage(false); }

    // ---- your place in each book ----
    property bool restoring: false
    readonly property string placeKey: [book.goal, single, side, book.dark, room.zoom, room.panX, room.panZ].join()
    onPlaceKeyChanged: if (book.wantOpen && !restoring) placeTimer.restart()
    Timer { id: placeTimer; interval: 700; onTriggered: root.savePlace() }
    function savePlace() {
        placeTimer.stop();
        if (!book.wantOpen) return;
        library.setPlace(book.path, Object.assign(library.place(book.path), { sheet: book.goal, side: side, single: single, dark: book.dark,
                                      zoom: +room.zoom.toFixed(3), panX: +room.panX.toFixed(2), panZ: +room.panZ.toFixed(2) }));
    }
    Component.onDestruction: savePlace()

    // What you ask for while the book is still opening happens as soon as it is open
    property var later: null
    readonly property bool bookReady: book.isOpen
    onBookReadyChanged: { const f = later; later = null; if (f && bookReady) f(); }
    function notYet(f) { if (book.isOpen) return false; if (book.wantOpen || pending !== "") later = f; return true; }

    // ---- turning ----
    function pageLabel() {
        const l = book.leftPage, r = book.rightPage, of = " of " + book.pages;
        if (single) return "Page " + ((side < 0 ? l : r) || l || r) + of;
        return l && r ? "Pages " + l + "–" + r + of : l || r ? "Page " + (l || r) + of : "The end";
    }
    function turn(n) {
        if (notYet(() => turn(n)) || book.model.grabbed) return false;
        const ok = book.turn(n);
        toast.show(ok ? pageLabel() : n > 0 ? "Last page" : "First page");
        return ok;
    }
    function goPage(p) {
        if (notYet(() => goPage(p))) return;
        p = Math.max(1, Math.min(book.pages, p));
        side = p % 2 ? 1 : -1;
        book.turnTo(Math.floor(p / 2));
        if (single) toSide(true);
        else if (leaning) room.panX = keepPan(side * book.w / 2, "x");
        toast.show(pageLabel());
    }
    function chapter(dir) {
        if (notYet(() => chapter(dir))) return;
        const list = text.chapters, l = book.leftPage || book.rightPage, r = book.rightPage || book.leftPage;
        if (list.length < 2) { turn(5 * dir); return; }
        const c = dir > 0 ? list.find(c => c.page > r) : list.filter(c => c.page < l).pop();
        if (!c) { toast.show(dir > 0 ? "Last chapter" : "First chapter"); return; }
        goPage(c.page);
        toast.show(c.title + "   ·   page " + c.page);
        toast.stay(2200);
    }

    // ---- one page at a time ----
    property bool single: false
    property int side: -1                       // which page of the spread you are on: -1 left, 1 right
    function onePage(top) {
        single = true;
        if (side < 0 ? !book.leftPage : !book.rightPage) side = -side;
        room.zoom = Math.max(1.05, Math.min(6, tanH * cam.seatReach * aspect / (book.w / 2 + 1)));
        toSide(top);
    }
    function toSide(top) { room.panX = keepPan(side * book.w / 2, "x"); if (top) room.panZ = keepPan(-1e3, "z"); }
    function twoPages() { single = false; room.zoom = 1; room.panX = room.panZ = 0; }
    function turnSingle(dir) {
        if (!book.isOpen) return false;
        if (side !== dir && (dir > 0 ? book.rightPage : book.leftPage)) side = dir;
        else if (dir > 0 ? !book.leftPage && !book.rightPage || 2 * book.goal + 1 >= book.pages : book.goal < 1) { toast.show(dir > 0 ? "Last page" : "First page"); return false; }
        else { book.turn(dir); side = -dir; }
        toSide(true);
        toast.show(pageLabel());
        return true;
    }

    // ---- searching ----
    function hitLabel() { return (text.current + 1) + " of " + text.count + (text.searching ? "+" : "") + "   “" + text.query + "”"; }
    function showHit() {
        const p = text.page(), r = text.where();
        if (!p || notYet(showHit)) return;
        if (p !== book.leftPage && p !== book.rightPage || single) goPage(p);
        if (leaning) {
            room.panX = single ? keepPan(side * book.w / 2, "x") : keepPan((p % 2 ? 0 : -book.w) + (r.x + r.width / 2) * book.w, "x");
            room.panZ = keepPan((r.y + r.height / 2 - 0.5) * book.h, "z");
        }
        toast.show(hitLabel());
        toast.stay(2200);
    }
    function search() {
        if (!book.wantOpen) return;
        prompt.ask("Search", false, q => { if (q.trim()) { toast.show("Searching…"); toast.stay(8000); text.find(q.trim(), book.leftPage || book.rightPage); } else text.clear(); });
    }
    function nextHit(dir) { if (text.step(dir)) showHit(); else toast.show(text.query ? "“" + text.query + "” is not in this book" : "Press / to search"); }

    // ---- the desk ----
    property bool quiet: false                  // keep the note about taking a book away on screen
    property string pending: autoOpen && startPdfs.length ? startPdfs[0] : ""                 // open this one as soon as it has reached the mat
    readonly property bool matClear: book.openness === 0
    onMatClearChanged: Qt.callLater(proceed)
    readonly property bool onMat: hasBook && book.out > 0.97
    onOnMatChanged: Qt.callLater(proceed)
    function proceed() {
        if (pending === "" || !matClear || library.indexOf(pending) < 0) return;
        if (library.selected !== pending) { library.selected = pending; return; }
        if (onMat) { pending = ""; Qt.callLater(openTheBook); }
    }
    function openPath(path) {
        if (book.wantOpen && book.path === path) return;
        closeTheBook();
        pending = path;
        proceed();
    }
    function bringBooks(paths) { finder.open = false; for (let k = 0; k < paths.length; ++k) library.add(paths[k], k === 0); }
    Connections {
        target: library
        function onArrived(path, open) { if (open) openPath(path); else if (library.count === 1) library.selected = path; }
        function onCrowdedOut(title) { toast.show("The desk is full, so “" + title + "” was put away"); toast.stay(4000); }
        function onSelectedChanged() { if (pending === "" && !quiet) nameBook(); quiet = false; }
    }
    function nameBook() {
        const i = library.indexOf(library.selected);
        if (i < 0) return;
        const b = library.get(i), at = library.place(b.path).sheet || 0;
        toast.show(b.title + (b.error ? "   ·   " + b.error : at > 0 ? "   ·   page " + 2 * at + " of " + b.pages : "   ·   " + b.pages + (b.pages === 1 ? " page" : " pages")));
        toast.stay(2600);
    }
    // h l: the pile to the left or right. j k: down or up in the pile yours belongs to.
    function choose(dx, dy) {
        if (book.leaving) return;
        const piles = [[], [], []];
        for (let k = 0; k < library.count; ++k) { const b = library.get(k); piles[b.pile].push(b.path); }
        if (library.count < 2) { toast.show(library.count ? "Press o to add another book" : "Press o to add a book"); return; }
        const p = piles.findIndex(l => l.includes(library.selected)), level = p < 0 ? 0 : piles[p].indexOf(library.selected);
        if (dy !== 0 && p >= 0 && piles[p].length > 1) {
            const to = level + dy;
            if (to >= 0 && to < piles[p].length) library.selected = piles[p][to];
            return;
        }
        const d = dx || -dy;
        for (let k = 1; k <= 3; ++k) {
            const q = ((Math.max(0, p) + d * k) % 3 + 3) % 3;
            if (piles[q].length && q !== p) { library.selected = piles[q][Math.min(level, piles[q].length - 1)]; return; }
        }
    }
    Component.onCompleted: {
        titleWanted("Folio");
        if (startPdfs.length) startTimer.start();
    }
    Timer { id: startTimer; interval: autoOpen ? 350 : 1; onTriggered: { for (let k = 0; k < startPdfs.length; ++k) library.add(startPdfs[k], k === 0 && autoOpen); if (!autoOpen) pick.start(); } }
    Timer { id: pick; interval: 60; repeat: true; onTriggered: if (library.indexOf(startPdfs[0]) >= 0) { stop(); library.selected = startPdfs[0]; } }
    onHasBookChanged: titleWanted(hasBook ? book.title + " - Folio" : "Folio")
    onBookChanged: titleWanted(hasBook ? book.title + " - Folio" : "Folio")
    DropArea {
        anchors.fill: parent
        onDropped: d => { const l = []; for (const u of d.urls) { const t = decodeURIComponent(u.toString()); if (/^file:\/\/.*\.pdf$/i.test(t)) l.push(t.slice(7)); }
                          if (l.length) { d.accept(); bringBooks(l); } else toast.show("Only PDFs go on the desk"); }
    }
    Column {
        anchors.centerIn: parent; spacing: 8
        visible: library.count === 0 && !finder.open && !keys.open && startPdfs.length === 0
        Text { anchors.horizontalCenter: parent.horizontalCenter; text: "Your desk is empty"; color: "white"; font { family: "SF Pro Text"; pixelSize: 22; bold: true } }
        Text { anchors.horizontalCenter: parent.horizontalCenter; text: "Press o to add a PDF, or drop one here"; color: "#e0b0b0"; font { family: "SF Pro Text"; pixelSize: 15 } }
    }

    readonly property bool leaning: book.wantOpen && room.zoom > 1.02
    function pan(axis, dir) {
        const v = tanH * cam.seatReach / room.zoom;                          // about half a screen
        if (axis === "x") room.panX = keepPan(room.panX + dir * v * aspect * 0.16, "x");
        else room.panZ = keepPan(room.panZ + dir * v * 0.16, "z");
    }
    function keepPan(v, axis) {
        const half = tanH * cam.seatReach / room.zoom * (axis === "x" ? aspect : 1);
        const edge = Math.max(0, (axis === "x" ? book.w : book.h / 2) + 0.7 - half);
        return Math.max(-edge, Math.min(edge, v));
    }
    // Leaning in from the whole spread goes to the left page first, or the right one if there is no left
    property real wasZoom: 1
    Connections {
        target: room
        function onZoomChanged() {
            if (room.reading && !root.restoring && !root.single && root.wasZoom <= 1.02 && room.zoom > 1.02 && room.panX === 0) room.panX = (book.leftPage ? -1 : 1) * book.w / 2;
            if (room.zoom <= 1.02) { room.panX = room.panZ = 0; root.single = false; }
            root.wasZoom = room.zoom;
        }
    }

    // Draw what you can see as sharply as the screen can show it, once you have stopped moving
    readonly property var viewpoint: [cam.position, cam.eulerRotation, cam.fieldOfView, width, height, book.isOpen]
    onViewpointChanged: sharpen.restart()
    Timer { id: sharpen; interval: 90; onTriggered: root.sharpenView() }
    function sharpenView() {
        const none = Qt.rect(0, 0, 0, 0);
        const perCm = height * Screen.devicePixelRatio / (2 * tanH * Math.max(1, cam.distance));
        const want = perCm * book.w * 1.15;                               // pixels across a whole page
        if (!book.isOpen || room.now.reading < 1 || want < book.pagePixels * 1.05) { book.leftView = none; book.rightView = none; book.sharpPixels = 0; return; }
        let x0 = 1e9, x1 = -1e9, z0 = 1e9, z1 = -1e9;
        for (const q of [[0, 0], [width, 0], [0, height], [width, height]]) {
            const a = view.mapTo3DScene(Qt.vector3d(q[0], q[1], 1)), b = view.mapTo3DScene(Qt.vector3d(q[0], q[1], 100));
            if (b.y >= a.y) { x0 = z0 = -1e3; x1 = z1 = 1e3; break; }
            const t = (pageY - a.y) / (b.y - a.y), x = a.x + (b.x - a.x) * t, z = a.z + (b.z - a.z) * t;
            x0 = Math.min(x0, x); x1 = Math.max(x1, x); z0 = Math.min(z0, z); z1 = Math.max(z1, z);
        }
        const u0 = x0 / book.w - 0.03, u1 = x1 / book.w + 0.03;           // -1..0 left page, 0..1 right page
        const v0 = Math.max(0, (z0 - bookAt.z) / book.h + 0.47), v1 = Math.min(1, (z1 - bookAt.z) / book.h + 0.53);
        const part = (a, b) => { a = Math.max(0, a); b = Math.min(1, b); return b > a && v1 > v0 ? Qt.rect(a, v0, b - a, v1 - v0) : none; };
        book.sharpPixels = Math.min(9000, Math.round(want / 100) * 100);
        book.leftView = part(u0 + 1, u1 + 1);
        book.rightView = part(u0, u1);
    }
    Binding { target: root.book; property: "even"; value: cam.square * 0.85 * cam.r }

    // for screenshots
    readonly property bool settled: hasBook && onMat && !pick.running && !startTimer.running && library.count >= startPdfs.length
    readonly property var testWords: ["harmonic", "rover", "zzz"]
    function find(k) { text.find(testWords[k], book.leftPage || book.rightPage); }
    function hold(sheet, t) { book.model.frozen = true; book.model.hold(sheet, t); }
    function release() { book.model.frozen = false; }
    function report() { console.log(JSON.stringify([library.count, library.selected, book.goal, book.leftPage, book.rightPage, single, side, text.count, text.current, text.chapters.length, room.zoom, room.panX, room.panZ, toast.text])); }
    function jump(sheet) { book.model.jump(sheet); }
    function openBook(o) { if (o > 0) openTheBook(); else closeTheBook(); }

    // ---- keyboard ----
    // Tapping moves one step; holding glides. Held keys are tracked by physical key, so letting go of
    // Shift first cannot leave one stuck.
    property var held: ({})
    property int heldCount: 0
    function press(e, key, dir) {
        held[e.nativeScanCode] = { key: key, dir: dir, since: Date.now() };
        heldCount = Object.keys(held).length;
        room.nudge(key, dir);
        if (!panel.open) toast.show(room.info(key).label + "   " + room.info(key).fmt(room[key]));
    }
    // Something other than a setting: once now, then every frame while held
    function repeat(e, once, act) {
        held[e.nativeScanCode] = { act: act, since: Date.now() };
        heldCount = Object.keys(held).length;
        once();
    }
    function turnKey(e, dir, n) {
        if (single && !(e.modifiers & Qt.ShiftModifier)) { let last = Date.now(); repeat(e, () => turnSingle(dir), () => { if (Date.now() - last > 380) { last = Date.now(); turnSingle(dir); } }); return; }
        repeat(e, () => turn(dir * n), () => { if (book.model.ready()) turn(dir); });
    }
    function panKey(e, axis, dir) {
        // at the end of a single page, carry on to the next one
        if (single && axis === "z" && Math.abs(room.panZ - keepPan(dir * 1e3, "z")) < 0.05) { if (turnSingle(dir) && dir < 0) room.panZ = keepPan(1e3, "z"); return; }
        repeat(e, () => pan(axis, dir), dt => pan(axis, dir * dt * 6));
    }
    property string count: ""                    // digits typed so far, as in 12g
    property bool gFirst: false
    function bookKey(e) {
        const shift = e.modifiers & Qt.ShiftModifier, n = Math.max(1, parseInt(count) || 1), given = count !== "", g = gFirst;
        if (/^[0-9]$/.test(e.text) && (e.text !== "0" || given)) { count = (count + e.text).slice(0, 5); toast.show(count + "…      g   go to that page"); toast.stay(4000); return true; }
        if (e.text === "") return false;         // Shift and friends on their own
        count = ""; gFirst = false;
        switch (e.key) {
        case Qt.Key_H: case Qt.Key_L: {
            const dir = e.key === Qt.Key_L ? 1 : -1;
            if (leaning && !single && !shift) panKey(e, "x", dir); else turnKey(e, dir, n);
            return true;
        }
        case Qt.Key_J: case Qt.Key_K: {
            const dir = e.key === Qt.Key_J ? 1 : -1;
            if (leaning && !shift) panKey(e, "z", dir); else chapter(dir);
            return true;
        }
        case Qt.Key_G:
            if (shift) goPage(given ? n : book.pages); else if (given) goPage(n); else if (g) goPage(1); else gFirst = true;
            return true;
        case Qt.Key_Escape: if (given) toast.hide(); else if (text.count || text.searching) text.clear(); else closeTheBook(); return true;
        }
        switch (e.text) {
        case "q": closeTheBook(); return true;
        case "/": search(); return true;
        case "n": nextHit(1); return true;
        case "N": nextHit(-1); return true;
        case "i": book.dark = !book.dark; toast.show(book.dark ? "Light and dark swapped" : "Pages as printed"); return true;
        case "s": if (single) twoPages(); else onePage(true); toast.show(single ? "One page" : "Two pages"); return true;
        }
        return false;
    }
    function deskKey(e) {
        switch (e.key) {
        case Qt.Key_Return: case Qt.Key_Enter: openTheBook(); return true;
        case Qt.Key_H: choose(-1, 0); return true;
        case Qt.Key_L: choose(1, 0); return true;
        case Qt.Key_J: choose(0, -1); return true;
        case Qt.Key_K: choose(0, 1); return true;
        }
        switch (e.text) {
        case "o": finder.show(); return true;
        case "x": if (hasBook && !book.leaving) { toast.show("Took “" + book.title + "” off the desk. The file is untouched.      u   put it back"); toast.stay(4500); quiet = true; book.leaving = true; } return true;
        case "u": if (!library.undoRemove()) toast.show("Nothing to put back"); return true;
        }
        return false;
    }
    function letGo() { held = {}; heldCount = 0; }
    readonly property bool windowActive: Window.active
    onWindowActiveChanged: if (!windowActive) letGo()
    FrameAnimation {
        running: root.heldCount > 0
        onTriggered: { for (const id in root.held) {
            const h = root.held[id];
            if (Date.now() - h.since < 250) continue;
            if (h.act) { h.act(Math.min(frameTime, 0.05)); continue; }
            room.nudge(h.key, h.dir * 10 * Math.min(frameTime, 0.05));
            if (!panel.open) toast.show(room.info(h.key).label + "   " + room.info(h.key).fmt(room[h.key]));
        } }
    }
    Keys.onReleased: e => {
        if (e.isAutoRepeat) return;
        delete held[e.nativeScanCode];
        heldCount = Object.keys(held).length;
    }
    readonly property var charKeys: ({
        "[": ["lamp", -1], "]": ["lamp", 1], "{": ["windowGlow", -1], "}": ["windowGlow", 1],
        ",": ["warmth", -1], ".": ["warmth", 1], "<": ["ambient", -1], ">": ["ambient", 1],
        "-": ["zoom", -1], "_": ["zoom", -1], "=": ["zoom", 1], "+": ["zoom", 1]
    })
    function dirKey(e) {
        const shift = e.modifiers & Qt.ShiftModifier;
        switch (e.key) {
        case Qt.Key_Left:  return [shift ? "seatX" : "yaw", -1];
        case Qt.Key_Right: return [shift ? "seatX" : "yaw", 1];
        case Qt.Key_Up:    return shift ? ["seatZ", -1] : ["pitch", 1];
        case Qt.Key_Down:  return shift ? ["seatZ", 1] : ["pitch", -1];
        case Qt.Key_PageUp:   return ["seatY", 1];
        case Qt.Key_PageDown: return ["seatY", -1];
        }
        return charKeys[e.text];
    }
    Keys.onPressed: e => {
        e.accepted = true;
        if (e.isAutoRepeat) return;
        if (keys.open) { keys.open = false; if (e.key === Qt.Key_Escape || e.key === Qt.Key_F1 || e.text === "?" || e.text === "q") return; }
        if (e.text === "?" || e.key === Qt.Key_F1) { keys.open = true; panel.open = false; letGo(); toast.hide(); return; }
        if (e.text === ":" || e.text === ";" || (e.text === "/" && !book.wantOpen && pending === "")) { panel.open = false; letGo(); toast.hide(); commands.show(); return; }
        if (e.key === Qt.Key_Tab) { panel.open = !panel.open; letGo(); toast.hide(); return; }
        if (panel.open) {
            switch (e.key) {
            case Qt.Key_Escape: panel.open = false; letGo(); return;
            case Qt.Key_J: panel.move(1); return;
            case Qt.Key_K: panel.move(-1); return;
            case Qt.Key_H: press(e, panel.currentKey, -1); return;
            case Qt.Key_L: press(e, panel.currentKey, 1); return;
            case Qt.Key_Backspace: room.reset(panel.currentKey); return;
            }
            if (e.text === "R") { room.resetAll(); return; }
        } else if (book.wantOpen || pending !== "" ? bookKey(e) : deskKey(e)) return;
        const d = dirKey(e);
        if (d) {
            if (panel.open) panel.current = room.list.findIndex(s => s.key === d[0]);
            press(e, d[0], d[1]);
        }
        else if (e.text === "v") { single = false; toast.show(room.nextView()); }
        else if (e.text === "0") { single = false; room.resetView(); toast.show(room.reading ? "Whole spread" : "Back to your seat"); }
        else if (e.text === "q") Qt.quit();
        else e.accepted = false;
    }

    // ---- the console ----
    // Changes how the book in front of you looks, and remembers it
    function dress(name, value, said) {
        if (!hasBook) throw "Put a book on the desk first";
        const look = Object.assign({}, book.look), place = library.place(book.path);
        if (value) look[name] = value; else delete look[name];
        place.look = look;
        library.setPlace(book.path, place);
        book.look = look;
        return said;
    }
    function colour(word) {
        for (const w of [word, "#" + word]) try { return Qt.color(w).toString(); } catch (e) {}
        throw "“" + word + "” is not a colour. Try a name like crimson, or #1a0a0a";
    }
    function needOpen() { if (!book.wantOpen) throw "Open the book first"; }
    function swapPages(on) { needOpen(); book.dark = on; return on ? "Light and dark swapped" : "Pages as printed"; }
    function roomSetting(key, word) {
        const s = room.info(key);
        if (word) {
            const n = parseFloat(word);
            if (!Number.isFinite(n)) throw "“" + word + "” is not a number";
            if (key === "zoom") single = false;
            room.set(key, key === "zoom" ? n : n / 100);
        }
        return s.label + "   " + s.fmt(room[key]);
    }
    // do(argument) returns what to say, or throws what went wrong. needs: what to type after it; may: the same, but optional
    readonly property var commandList: [
        { name: "dark others",  about: "dark page edges, for a PDF that is already dark", go: () => dress("others", "dark", "Dark paper") },
        { name: "light others", about: "page edges back to white", go: () => dress("others", "", "White paper") },
        { name: "others",       needs: "colour", about: "page edges in any colour", go: a => dress("others", colour(a), "Page edges   " + a) },
        { name: "cover",        needs: "colour", about: "colour of the cover's cloth", go: a => dress("cover", colour(a), "Cover   " + a) },
        { name: "ribbon",       needs: "colour", about: "colour of the ribbon", go: a => dress("ribbon", colour(a), "Ribbon   " + a) },
        { name: "dark pages",   about: "swap light and dark on the pages", go: () => swapPages(true) },
        { name: "light pages",  about: "pages as printed", go: () => swapPages(false) },
        { name: "page",         needs: "number", about: "go to a page", go: a => { needOpen(); if (!/^\d+$/.test(a)) throw "“" + a + "” is not a page number"; goPage(+a); return pageLabel(); } },
        { name: "find",         needs: "words", about: "search the book", go: a => { needOpen(); text.find(a, book.leftPage || book.rightPage); return "Searching…"; } },
        { name: "lamp",         may: "percent", about: "how bright the lamp is", go: a => roomSetting("lamp", a) },
        { name: "warmth",       may: "percent", about: "how warm its light is", go: a => roomSetting("warmth", a) },
        { name: "window",       may: "percent", about: "glow from the window", go: a => roomSetting("windowGlow", a) },
        { name: "room",         may: "percent", about: "light in the rest of the room", go: a => roomSetting("ambient", a) },
        { name: "sway",         may: "percent", about: "how much your head follows the mouse", go: a => roomSetting("sway", a) },
        { name: "zoom",         may: "times", about: "how far you lean in, 1 to 6", go: a => roomSetting("zoom", a) },
        { name: "reset book",   about: "this book's own colours again", go: () => { for (const k of ["others", "cover", "ribbon"]) dress(k, ""); return "This book looks as it did"; } },
        { name: "reset room",   about: "every room setting back to normal", go: () => { single = false; room.resetAll(); return "The room is back to normal"; } }
    ]

    // ---- mouse ----
    // Where a point on the screen falls on the page (or desk), measured from the open book's spine
    function onPage(mx, my) {
        const a = view.mapTo3DScene(Qt.vector3d(mx, my, 1)), b = view.mapTo3DScene(Qt.vector3d(mx, my, 100));
        const t = (pageY - a.y) / (b.y - a.y);
        return Qt.point(a.x + (b.x - a.x) * t - bookAt.x, a.z + (b.z - a.z) * t - bookAt.z);
    }
    function zoomAt(steps, mx, my) {
        if (!book.isOpen) { room.nudge("zoom", steps); return; }
        const at = onPage(mx, my), was = room.zoom, x = room.panX, z = room.panZ;
        single = false;
        room.nudge("zoom", steps);
        const k = was / room.zoom;                                       // keep what is under the pointer there
        room.panX = keepPan(at.x + (x - at.x) * k, "x"); room.panZ = keepPan(at.y + (z - at.y) * k, "z");
    }
    // Which book is at this point of the screen. (View3D.pick() lags behind books that have moved.)
    function bookUnder(mx, my) {
        let best = null, top = -1;
        for (let k = 0; k < books.count; ++k) {
            const b = books.objectAt(k);
            if (!b || b.leaving) continue;
            const x = b.w + b.over, z = b.h / 2 + b.over, t = b.thick;
            const p = [[0, t, -z], [x, t, -z], [x, t, z], [0, t, z], [0, 0, -z], [x, 0, -z], [x, 0, z], [0, 0, z]].map(c => view.mapFrom3DScene(b.mapPositionToScene(Qt.vector3d(c[0], c[1], c[2]))));
            const inside = f => {                // the four corners of a side go round one way or the other
                let sign = 0;
                for (let n = 0; n < 4; ++n) {
                    const u = p[f[n]], v = p[f[(n + 1) % 4]], side = Math.sign((v.x - u.x) * (my - u.y) - (v.y - u.y) * (mx - u.x));
                    if (side && sign && side !== sign) return false;
                    sign = side || sign;
                }
                return true;
            };
            const high = b.chosen ? 1e3 : b.under;
            if (high > top && [[0, 1, 2, 3], [3, 2, 6, 7], [0, 3, 7, 4], [1, 2, 6, 5]].some(inside)) { best = b; top = high; }
        }
        return best;
    }
    MouseArea {
        id: mouse
        anchors.fill: view
        z: -0.5
        property string doing: ""                // "", "maybe" (pressed on a page), "leaf", "pan"
        property point from; property point pressed; property real ratio: 1; property real speed: 0; property real lastX: 0; property double lastTime: 0
        cursorShape: doing === "leaf" || doing === "pan" ? Qt.ClosedHandCursor : Qt.ArrowCursor
        function spineX() { return view.mapFrom3DScene(Qt.vector3d(root.bookAt.x, root.pageY, root.bookAt.z + root.book.h / 2)).x; }
        // The corner's place on the screen at stage t, so it can be kept under the pointer
        function cornerX(t) { const c = root.book.model.corner(t); return view.mapFrom3DScene(Qt.vector3d(root.bookAt.x + c.x, root.bookAt.y + c.y, root.bookAt.z + root.book.h / 2)).x; }
        onPressed: e => {
            root.forceActiveFocus();
            doing = "";
            if (!root.book.isOpen) return;
            pressed = Qt.point(e.x, e.y); from = root.onPage(e.x, e.y);
            if (root.leaning) { doing = "pan"; grab = Qt.point(room.panX, room.panZ); }
            else if (Math.abs(from.x) < root.book.w + 1 && Math.abs(from.y) < root.book.h / 2 + 1) doing = "maybe";
        }
        property point grab
        onPositionChanged: e => {
            if (doing === "pan") {
                const cm = 2 * root.tanH * cam.distance / root.height;
                room.panX = root.keepPan(grab.x - (e.x - pressed.x) * cm, "x"); room.panZ = root.keepPan(grab.y - (e.y - pressed.y) * cm, "z");
                return;
            }
            if (doing === "maybe" && Math.hypot(e.x - pressed.x, e.y - pressed.y) > 6) {
                const dir = from.x > 0 ? 1 : -1;
                if (!root.book.model.grab(dir)) { doing = ""; return; }
                doing = "leaf";
                const s = spineX(), reach = Math.abs(cornerX(dir > 0 ? 0 : 1) - s);
                ratio = reach / Math.max(reach * 0.35, Math.abs(pressed.x - s));   // hold it anywhere, not just by the edge
                lastX = e.x; lastTime = Date.now(); speed = 0;
            }
            if (doing !== "leaf") return;
            const now = Date.now(), dt = Math.max(1, now - lastTime) / 1000;
            speed = 0.6 * speed + 0.4 * (e.x - lastX) / dt; lastX = e.x; lastTime = now;
            const s = spineX(), want = s + (e.x - s) * ratio;
            let lo = 0, hi = 1;
            for (let k = 0; k < 12; ++k) { const m = (lo + hi) / 2; if (cornerX(m) > want) lo = m; else hi = m; }
            root.book.model.pull((lo + hi) / 2);
        }
        onReleased: e => {
            if (doing === "leaf") {
                if (Date.now() - lastTime > 120) speed = 0;
                root.book.model.letGo(speed * 2 * root.tanH * cam.distance / root.height);
                toast.show(root.pageLabel());
            } else if (doing === "maybe" && Math.abs(from.x) > root.book.w * 0.82) root.turn(from.x > 0 ? 1 : -1);
            else if (!root.book.wantOpen) {
                const b = root.bookUnder(e.x, e.y);
                if (b && b.chosen) root.openTheBook(); else if (b) library.selected = b.path;
            }
            doing = "";
        }
        onCanceled: { if (doing === "leaf") root.book.model.letGo(0); doing = ""; }
        onDoubleClicked: e => {
            if (!root.book.isOpen) return;
            if (root.leaning) { root.twoPages(); return; }
            const at = root.onPage(e.x, e.y);
            if (Math.abs(at.x) > root.book.w * 0.82 || Math.abs(at.y) > root.book.h / 2) return;
            room.zoom = 2.2; room.panX = root.keepPan(at.x, "x"); room.panZ = root.keepPan(at.y, "z");
        }
        property real wheelLeft: 0
        onWheel: e => {
            const dx = e.angleDelta.x / 120, dy = e.angleDelta.y / 120;
            if (e.modifiers & Qt.ControlModifier) { root.zoomAt(dy, e.x, e.y); toast.show("Zoom   " + room.info("zoom").fmt(room.zoom)); return; }
            if (!root.book.isOpen) return;
            if (root.leaning) { root.pan("z", -dy); if (dx) root.pan("x", -dx); return; }
            wheelLeft += dy + dx;
            while (Math.abs(wheelLeft) >= 1) { const d = wheelLeft > 0 ? -1 : 1; wheelLeft += d; root.turn(d); }
        }
    }

    RoomPanel {
        id: panel
        room: root.room
        anchors { right: parent.right; rightMargin: 24; verticalCenter: parent.verticalCenter }
    }

    Console {
        id: commands
        anchors { horizontalCenter: parent.horizontalCenter; bottom: parent.bottom; bottomMargin: 28 }
        list: root.commandList
        onDid: text => { toast.show(text); toast.stay(2600); }
    }
    KeysPanel { id: keys; anchors.centerIn: parent }
    Finder { id: finder; anchors.centerIn: parent; onPicked: path => root.bringBooks([path]) }
    Prompt { id: prompt; anchors { horizontalCenter: parent.horizontalCenter; bottom: parent.bottom; bottomMargin: 28 } }

    // Small pill naming what just changed
    Rectangle {
        id: toast
        property alias text: label.text
        function show(t) { label.text = t; opacity = 1; fade.interval = 1300; fade.restart(); }
        function stay(ms) { fade.interval = ms; fade.restart(); }
        function hide() { opacity = 0; }
        anchors { horizontalCenter: parent.horizontalCenter; bottom: parent.bottom; bottomMargin: 28 }
        width: Math.min(label.implicitWidth, parent.width - 90) + 36; height: 36; radius: 18
        color: "#c80c0000"; border { width: 1; color: "red" }
        opacity: 0; visible: opacity > 0 && !prompt.open && !commands.open
        Behavior on opacity { NumberAnimation { duration: 200 } }
        Text { id: label; anchors.centerIn: parent; width: Math.min(implicitWidth, toast.parent.width - 90); elide: Text.ElideMiddle; color: "white"; font { family: "SF Pro Text"; pixelSize: 14; features: ({ "tnum": 1 }) } }
        Timer { id: fade; onTriggered: toast.hide() }
        Component.onCompleted: { if (!autoOpen || !startPdfs.length) { show(library.count || startPdfs.length ? "Enter   open the book      o   add a PDF      ?   all keys" : "?   all keys"); stay(4000); } }
    }
}
